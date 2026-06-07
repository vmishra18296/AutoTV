#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>
#include <memory>

#include "core/logging/structured_logger.h"
#include "core/logging/log_sink.h"
#include "repository/implementations/trace_repository.h"
#include "repository/implementations/api_health_repository.h"
#include "repository/implementations/crash_repository.h"
#include "repository/implementations/session_repository.h"
#include "services/trace_engine/trace_engine.h"
#include "services/rca_engine/root_cause_analyzer.h"
#include "services/anomaly_engine/anomaly_detector.h"
#include "services/payload_diff/payload_diff_engine.h"
#include "services/replay_engine/trace_replay_engine.h"
#include "services/export/export_service.h"
#include "controllers/trace_controller.h"
#include "controllers/dashboard_controller.h"
#include "controllers/health_controller.h"
#include "controllers/replay_controller.h"
#include "controllers/export_controller.h"
#include "websocket/websocket_server.h"
#include "websocket/log_stream_handler.h"
#include "websocket/trace_stream_handler.h"

using namespace AutoTV;

int main(int argc, char *argv[]) {
    // Suppress noisy Qt SQL debug messages when DB is unavailable
    qputenv("QT_LOGGING_RULES", "qt.sql*=false");

    QGuiApplication app(argc, argv);
    app.setApplicationName("AutoTV");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("AutoTV");

    QQuickStyle::setStyle("Material");

    // ===== Initialize Logging =====
    auto& logger = StructuredLogger::instance();
    logger.setServiceName("AutoTV");
    logger.setLayerName("Platform");
    logger.setMinLevel(LogLevel::Debug);
    logger.addSink(std::make_shared<ConsoleLogSink>());
    logger.addSink(std::make_shared<FileLogSink>("autotv.log"));

    logger.info("AutoTV Automotive Observability Platform starting...",
                QJsonObject{{"version", "1.0.0"}});

    // ===== Initialize Repositories =====
    auto traceRepo = std::make_shared<TraceRepository>();
    if (!traceRepo->initialize("localhost", 5432, "autotv", "autotv", "autotv_secure_pwd")) {
        logger.error("Failed to connect to database. Running in demo mode.");
    }

    auto healthRepo = std::make_shared<ApiHealthRepository>();
    auto crashRepo = std::make_shared<CrashRepository>();
    auto sessionRepo = std::make_shared<SessionRepository>();

    // ===== Initialize Services =====
    auto traceEngine = std::make_unique<TraceEngine>(traceRepo);
    auto rcaEngine = std::make_unique<RootCauseAnalyzer>(traceRepo);
    auto anomalyDetector = std::make_unique<AnomalyDetector>(traceRepo, crashRepo);
    auto payloadDiff = std::make_unique<PayloadDiffEngine>();
    auto replayEngine = std::make_unique<TraceReplayEngine>(traceRepo);
    auto exportService = std::make_unique<ExportService>();

    // Connect anomaly detector to trace engine
    QObject::connect(traceEngine.get(), &TraceEngine::spanRecorded,
                     anomalyDetector.get(), &AnomalyDetector::processSpan);

    // ===== Initialize WebSocket Server =====
    auto wsServer = std::make_unique<WebSocketServer>(8765);
    wsServer->start();

    auto logStreamHandler = std::make_unique<LogStreamHandler>(wsServer.get());
    logStreamHandler->startStreaming();

    auto traceStreamHandler = std::make_unique<TraceStreamHandler>(
        wsServer.get(), traceEngine.get());
    traceStreamHandler->startStreaming();

    // Add WebSocket log sink
    logger.addSink(std::make_shared<WebSocketLogSink>(
        [&wsServer](const QJsonObject& entry) {
            wsServer->broadcast("log.entry", entry);
        }));

    // ===== Initialize Controllers (MVVM ViewModels) =====
    auto traceController = std::make_unique<TraceController>(
        traceEngine.get(), rcaEngine.get());
    auto dashboardController = std::make_unique<DashboardController>(traceRepo, healthRepo);
    auto healthController = std::make_unique<HealthController>(
        crashRepo, anomalyDetector.get());
    auto replayController = std::make_unique<ReplayController>(replayEngine.get());
    auto exportController = std::make_unique<ExportController>(exportService.get());

    // ===== Setup QML Engine =====
    QQmlApplicationEngine engine;

    // Expose controllers to QML
    engine.rootContext()->setContextProperty("traceController", traceController.get());
    engine.rootContext()->setContextProperty("dashboardController", dashboardController.get());
    engine.rootContext()->setContextProperty("healthController", healthController.get());
    engine.rootContext()->setContextProperty("replayController", replayController.get());
    engine.rootContext()->setContextProperty("exportController", exportController.get());
    engine.rootContext()->setContextProperty("payloadDiff", payloadDiff.get());

    // Load QML
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed,
                     &app, []() { QCoreApplication::exit(-1); },
                     Qt::QueuedConnection);
    engine.loadFromModule("AutoTV", "Main");

    logger.info("AutoTV platform initialized successfully",
                QJsonObject{{"wsPort", 8765}, {"dashboards", 7}});

    return app.exec();
}
