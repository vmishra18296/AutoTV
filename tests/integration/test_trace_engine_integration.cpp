#include <QtTest>
#include "core/tracing/distributed_tracer.h"
#include "services/trace_engine/trace_engine.h"

using namespace AutoTV;

class MockTraceRepoForIntegration : public ITraceRepository {
public:
    std::vector<Trace> savedTraces;
    bool saveTrace(const Trace& t) override { savedTraces.push_back(t); return true; }
    std::optional<Trace> getTraceById(const QString&) override { return std::nullopt; }
    bool updateTrace(const Trace&) override { return true; }
    bool deleteTrace(const QString&) override { return true; }
    bool saveSpan(const Span&) override { return true; }
    std::vector<Span> getSpansByTraceId(const QString&) override { return {}; }
    std::vector<Span> getSpansByLayer(LayerType, int) override { return {}; }
    std::vector<TraceSummary> getRecentTraces(int) override { return {}; }
    std::vector<TraceSummary> getTracesByStatus(EventStatus, int) override { return {}; }
    std::vector<TraceSummary> getTracesByTimeRange(const QDateTime&, const QDateTime&) override { return {}; }
    std::vector<TraceSummary> searchTraces(const QString&, int) override { return {}; }
    std::vector<LayerLatency> getLayerLatencies(int) override { return {}; }
    std::vector<qint64> getLatencyTimeSeries(LayerType, const QDateTime&, const QDateTime&) override { return {}; }
    int getTotalTraceCount() override { return static_cast<int>(savedTraces.size()); }
    int getErrorTraceCount(int) override { return 0; }
};

class TestTraceEngineIntegration : public QObject {
    Q_OBJECT

private slots:
    void testFullTraceLifecycle() {
        auto repo = std::make_shared<MockTraceRepoForIntegration>();
        TraceEngine engine(repo);

        QSignalSpy completedSpy(&engine, &TraceEngine::traceCompleted);

        // Start transaction
        QString traceId = engine.startTransaction("IVI_Speed_Update");
        QVERIFY(!traceId.isEmpty());
        QCOMPARE(traceId.length(), 32);

        // Record spans through all layers
        QVERIFY(engine.recordLayerSpan(traceId, "initRequest", "Mobile App", "success", 15,
            QJsonObject{{"speed", 120}}, QJsonObject{{"ack", true}}));

        QVERIFY(engine.recordLayerSpan(traceId, "routeToMiddleware", "API Layer", "success", 8));
        QVERIFY(engine.recordLayerSpan(traceId, "processCommand", "Middleware", "success", 12));
        QVERIFY(engine.recordLayerSpan(traceId, "halWrite", "Vehicle HAL", "success", 5));
        QVERIFY(engine.recordLayerSpan(traceId, "someipSend", "SOME/IP", "success", 3));
        QVERIFY(engine.recordLayerSpan(traceId, "gatewayForward", "Gateway ECU", "success", 7));
        QVERIFY(engine.recordLayerSpan(traceId, "canTransmit", "CAN/CAN FD", "success", 2));
        QVERIFY(engine.recordLayerSpan(traceId, "updateDisplay", "Instrument Cluster", "success", 4));

        // Complete transaction
        QVERIFY(engine.completeTransaction(traceId));

        // Verify trace was persisted
        QCOMPARE(static_cast<int>(repo->savedTraces.size()), 1);
        QCOMPARE(static_cast<int>(repo->savedTraces[0].spans.size()), 8);
        QCOMPARE(repo->savedTraces[0].overallStatus, EventStatus::Success);
    }

    void testTraceWithFailure() {
        auto repo = std::make_shared<MockTraceRepoForIntegration>();
        TraceEngine engine(repo);

        QString traceId = engine.startTransaction("Failed_CAN_Write");

        engine.recordLayerSpan(traceId, "send", "Mobile App", "success", 10);
        engine.recordLayerSpan(traceId, "route", "API Layer", "success", 5);
        engine.recordLayerSpan(traceId, "canWrite", "CAN/CAN FD", "failure", 1000,
            {}, {}, "CAN bus error: Bus Off");

        QVERIFY(engine.completeTransaction(traceId));

        QCOMPARE(repo->savedTraces[0].overallStatus, EventStatus::Failure);
    }

    void testRecordSpanOnInvalidTrace() {
        auto repo = std::make_shared<MockTraceRepoForIntegration>();
        TraceEngine engine(repo);

        bool result = engine.recordLayerSpan("nonexistent_trace", "op", "API Layer", "success", 10);
        QVERIFY(!result);
    }

    void testMultipleConcurrentTraces() {
        auto repo = std::make_shared<MockTraceRepoForIntegration>();
        TraceEngine engine(repo);

        QString trace1 = engine.startTransaction("Transaction_A");
        QString trace2 = engine.startTransaction("Transaction_B");
        QString trace3 = engine.startTransaction("Transaction_C");

        QVERIFY(trace1 != trace2);
        QVERIFY(trace2 != trace3);

        engine.recordLayerSpan(trace1, "op1", "Mobile App", "success", 10);
        engine.recordLayerSpan(trace2, "op2", "API Layer", "success", 20);
        engine.recordLayerSpan(trace3, "op3", "SOME/IP", "timeout", 5000);

        engine.completeTransaction(trace1);
        engine.completeTransaction(trace2);
        engine.completeTransaction(trace3);

        QCOMPARE(static_cast<int>(repo->savedTraces.size()), 3);
    }
};

QTEST_MAIN(TestTraceEngineIntegration)
#include "test_trace_engine_integration.moc"
