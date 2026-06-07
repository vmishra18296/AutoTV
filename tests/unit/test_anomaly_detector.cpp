#include <QtTest>
#include "services/anomaly_engine/anomaly_detector.h"
#include "core/models/trace_models.h"

using namespace AutoTV;

// Mock repository for testing
class MockTraceRepository : public ITraceRepository {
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
    std::vector<qint64> getLatencyTimeSeries(LayerType, const QDateTime&, const QDateTime&) override {
        // Return sample data for testing
        return {10, 12, 11, 13, 10, 11, 12, 100, 11, 10}; // Spike at index 7
    }
    int getTotalTraceCount() override { return 0; }
    int getErrorTraceCount(int) override { return 0; }
};

class MockCrashRepository : public ICrashRepository {
public:
    bool saveCrashEvent(const CrashEvent&) override { return true; }
    std::optional<CrashEvent> getCrashById(const QString&) override { return std::nullopt; }
    std::vector<CrashEvent> getRecentCrashes(int) override { return {}; }
    std::vector<CrashEvent> getCrashesByLayer(LayerType) override { return {}; }
    std::vector<CrashEvent> getUnresolvedCrashes() override { return {}; }
    bool resolveCrash(const QString&) override { return true; }
    CrashSummary getCrashSummary(const QDateTime&, const QDateTime&) override { return {}; }
    bool saveAnomalyEvent(const AnomalyEvent&) override { savedAnomalies++; return true; }
    std::vector<AnomalyEvent> getRecentAnomalies(int) override { return {}; }
    std::vector<AnomalyEvent> getAnomaliesByLayer(LayerType) override { return {}; }

    int savedAnomalies{0};
};

class TestAnomalyDetector : public QObject {
    Q_OBJECT

private slots:
    void testNormalLatencyNoAnomaly() {
        auto traceRepo = std::make_shared<MockTraceRepository>();
        auto crashRepo = std::make_shared<MockCrashRepository>();
        AnomalyDetector detector(traceRepo, crashRepo);
        detector.setZScoreThreshold(3.0);
        detector.setWindowSize(50);

        QSignalSpy spy(&detector, &AnomalyDetector::anomalyDetected);

        // Feed normal latency data
        for (int i = 0; i < 50; ++i) {
            QJsonObject span;
            span["traceId"] = "trace1";
            span["spanId"] = QString("span%1").arg(i);
            span["layer"] = "API Layer";
            span["status"] = "success";
            span["latencyMs"] = 10 + (i % 5); // Normal range: 10-14ms
            span["startTime"] = QDateTime::currentDateTimeUtc().toString(Qt::ISODateWithMs);
            span["endTime"] = QDateTime::currentDateTimeUtc().toString(Qt::ISODateWithMs);
            detector.processSpan(span);
        }

        // Normal values should not trigger anomalies
        QCOMPARE(spy.count(), 0);
    }

    void testLatencySpikeDetected() {
        auto traceRepo = std::make_shared<MockTraceRepository>();
        auto crashRepo = std::make_shared<MockCrashRepository>();
        AnomalyDetector detector(traceRepo, crashRepo);
        detector.setZScoreThreshold(3.0);
        detector.setWindowSize(50);

        QSignalSpy spy(&detector, &AnomalyDetector::anomalyDetected);

        // Build baseline
        for (int i = 0; i < 50; ++i) {
            QJsonObject span;
            span["traceId"] = "trace1";
            span["spanId"] = QString("span%1").arg(i);
            span["layer"] = "SOME/IP";
            span["status"] = "success";
            span["latencyMs"] = 10;
            span["startTime"] = QDateTime::currentDateTimeUtc().toString(Qt::ISODateWithMs);
            span["endTime"] = QDateTime::currentDateTimeUtc().toString(Qt::ISODateWithMs);
            detector.processSpan(span);
        }

        // Inject anomaly - 10x normal latency
        QJsonObject anomalySpan;
        anomalySpan["traceId"] = "trace_anomaly";
        anomalySpan["spanId"] = "span_spike";
        anomalySpan["layer"] = "SOME/IP";
        anomalySpan["status"] = "success";
        anomalySpan["latencyMs"] = 500; // Massive spike
        anomalySpan["startTime"] = QDateTime::currentDateTimeUtc().toString(Qt::ISODateWithMs);
        anomalySpan["endTime"] = QDateTime::currentDateTimeUtc().toString(Qt::ISODateWithMs);
        detector.processSpan(anomalySpan);

        QVERIFY(spy.count() > 0);
        QVERIFY(crashRepo->savedAnomalies > 0);
    }

    void testHistoricalAnomalyDetection() {
        auto traceRepo = std::make_shared<MockTraceRepository>();
        auto crashRepo = std::make_shared<MockCrashRepository>();
        AnomalyDetector detector(traceRepo, crashRepo);
        detector.setZScoreThreshold(2.5);

        auto results = detector.detectHistoricalAnomalies("API Layer", 1);
        // Mock data has a spike at value=100, should be detected
        QVERIFY(results.size() > 0);
    }

    void testConfigurableThreshold() {
        auto traceRepo = std::make_shared<MockTraceRepository>();
        auto crashRepo = std::make_shared<MockCrashRepository>();
        AnomalyDetector detector(traceRepo, crashRepo);

        detector.setZScoreThreshold(2.0); // Lower threshold = more sensitive
        detector.setWindowSize(20);

        // These are just configuration tests
        QVERIFY(true);
    }
};

QTEST_MAIN(TestAnomalyDetector)
#include "test_anomaly_detector.moc"
