#include <QtTest>
#include <QElapsedTimer>
#include <QSignalSpy>
#include "services/anomaly_engine/anomaly_detector.h"
#include "core/models/layer_types.h"

using namespace AutoTV;

class MockTraceRepoForLatencyPerf : public ITraceRepository {
public:
    bool saveTrace(const Trace&) override { return true; }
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
    int getTotalTraceCount() override { return 0; }
    int getErrorTraceCount(int) override { return 0; }
};

class MockCrashRepoForLatencyPerf : public ICrashRepository {
public:
    bool saveCrashEvent(const CrashEvent&) override { return true; }
    std::optional<CrashEvent> getCrashById(const QString&) override { return std::nullopt; }
    std::vector<CrashEvent> getRecentCrashes(int) override { return {}; }
    std::vector<CrashEvent> getCrashesByLayer(LayerType) override { return {}; }
    std::vector<CrashEvent> getUnresolvedCrashes() override { return {}; }
    bool resolveCrash(const QString&) override { return true; }
    CrashSummary getCrashSummary(const QDateTime&, const QDateTime&) override { return {}; }
    bool saveAnomalyEvent(const AnomalyEvent&) override { return true; }
    std::vector<AnomalyEvent> getRecentAnomalies(int) override { return {}; }
    std::vector<AnomalyEvent> getAnomaliesByLayer(LayerType) override { return {}; }
};

class TestLatencyDetection : public QObject {
    Q_OBJECT

private:
    static QJsonObject makeSpanJson(LayerType layer, qint64 latencyMs) {
        return QJsonObject{
            {"spanId", "s1"}, {"traceId", "t1"}, {"operationName", "op"},
            {"layer", layerTypeToString(layer)}, {"status", "Success"},
            {"latencyMs", latencyMs}
        };
    }

private slots:
    void testAnomalyDetectionThroughput() {
        auto traceRepo = std::make_shared<MockTraceRepoForLatencyPerf>();
        auto crashRepo = std::make_shared<MockCrashRepoForLatencyPerf>();
        AnomalyDetector detector(traceRepo, crashRepo);
        detector.setZScoreThreshold(3.0);
        detector.setWindowSize(100);

        // Feed normal data first to establish baseline
        for (int i = 0; i < 100; ++i) {
            detector.processSpan(makeSpanJson(LayerType::MobileApp, 50 + (i % 10)));
            detector.processSpan(makeSpanJson(LayerType::ApiLayer, 30 + (i % 8)));
            detector.processSpan(makeSpanJson(LayerType::SOMEIP, 10 + (i % 5)));
        }

        // Benchmark anomaly detection with mixed data
        const int count = 10000;
        QElapsedTimer timer;

        timer.start();
        for (int i = 0; i < count; ++i) {
            LayerType layer = static_cast<LayerType>(i % 8);
            qint64 latency = (i % 100 == 0) ? 5000 : 50; // 1% anomalies
            detector.processSpan(makeSpanJson(layer, latency));
        }
        qint64 elapsed = timer.elapsed();

        double opsPerSec = (count * 1000.0) / elapsed;
        qDebug() << "Anomaly detection:" << opsPerSec << "data points/sec (" << elapsed << "ms for" << count << ")";
        QVERIFY2(elapsed < 5000, "Anomaly detection too slow (> 5s for 10K data points)");
    }

    void testZScoreCalculationPerf() {
        auto traceRepo = std::make_shared<MockTraceRepoForLatencyPerf>();
        auto crashRepo = std::make_shared<MockCrashRepoForLatencyPerf>();
        AnomalyDetector detector(traceRepo, crashRepo);
        detector.setZScoreThreshold(3.0);
        detector.setWindowSize(500);

        // Fill window with data
        for (int i = 0; i < 500; ++i) {
            detector.processSpan(makeSpanJson(LayerType::Middleware, 100 + (i % 20)));
        }

        // Benchmark z-score calculation
        const int count = 50000;
        QElapsedTimer timer;

        timer.start();
        for (int i = 0; i < count; ++i) {
            detector.processSpan(makeSpanJson(LayerType::Middleware, 100 + (i % 20)));
        }
        qint64 elapsed = timer.elapsed();

        double opsPerSec = (count * 1000.0) / elapsed;
        qDebug() << "Z-score calculation:" << opsPerSec << "ops/sec with window=500 (" << elapsed << "ms for" << count << ")";
        QVERIFY2(elapsed < 10000, "Z-score too slow (> 10s for 50K iterations with window=500)");
    }

    void testAnomalyDetectionAccuracy() {
        auto traceRepo = std::make_shared<MockTraceRepoForLatencyPerf>();
        auto crashRepo = std::make_shared<MockCrashRepoForLatencyPerf>();
        AnomalyDetector detector(traceRepo, crashRepo);
        detector.setZScoreThreshold(3.0);
        detector.setWindowSize(100);

        QSignalSpy anomalySpy(&detector, &AnomalyDetector::anomalyDetected);

        // Establish baseline: latency around 50ms
        for (int i = 0; i < 100; ++i) {
            detector.processSpan(makeSpanJson(LayerType::GatewayECU, 50 + (i % 5)));
        }

        // Inject clear anomaly: 500ms (10x normal)
        detector.processSpan(makeSpanJson(LayerType::GatewayECU, 500));

        // Should detect at least one anomaly
        QVERIFY(anomalySpy.count() >= 1);
    }

    void testNoFalsePositives() {
        auto traceRepo = std::make_shared<MockTraceRepoForLatencyPerf>();
        auto crashRepo = std::make_shared<MockCrashRepoForLatencyPerf>();
        AnomalyDetector detector(traceRepo, crashRepo);
        detector.setZScoreThreshold(3.0);
        detector.setWindowSize(100);

        QSignalSpy anomalySpy(&detector, &AnomalyDetector::anomalyDetected);

        // Feed consistent data - no anomalies expected
        for (int i = 0; i < 200; ++i) {
            detector.processSpan(makeSpanJson(LayerType::CAN_CANFD, 20 + (i % 3)));
        }

        QCOMPARE(anomalySpy.count(), 0);
    }
};

QTEST_MAIN(TestLatencyDetection)
#include "test_latency_detection.moc"
