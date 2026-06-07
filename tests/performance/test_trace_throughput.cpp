#include <QtTest>
#include <QElapsedTimer>
#include "core/tracing/trace_id_generator.h"
#include "services/trace_engine/trace_engine.h"

using namespace AutoTV;

class MockTraceRepoForPerf : public ITraceRepository {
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

class TestTraceThroughput : public QObject {
    Q_OBJECT

private slots:
    void testTraceIdGenerationThroughput() {
        auto& gen = TraceIdGenerator::instance();
        const int count = 100000;
        QElapsedTimer timer;

        timer.start();
        for (int i = 0; i < count; ++i) {
            (void)gen.generateTraceId();
        }
        qint64 elapsed = timer.elapsed();

        double opsPerSec = (count * 1000.0) / elapsed;
        qDebug() << "TraceId generation: " << opsPerSec << " ops/sec (" << elapsed << "ms for" << count << ")";
        QVERIFY2(elapsed < 5000, "Trace ID generation too slow (> 5s for 100K)");
    }

    void testSpanIdGenerationThroughput() {
        auto& gen = TraceIdGenerator::instance();
        const int count = 100000;
        QElapsedTimer timer;

        timer.start();
        for (int i = 0; i < count; ++i) {
            (void)gen.generateSpanId();
        }
        qint64 elapsed = timer.elapsed();

        double opsPerSec = (count * 1000.0) / elapsed;
        qDebug() << "SpanId generation: " << opsPerSec << " ops/sec (" << elapsed << "ms for" << count << ")";
        QVERIFY2(elapsed < 5000, "Span ID generation too slow (> 5s for 100K)");
    }

    void testTransactionThroughput() {
        auto repo = std::make_shared<MockTraceRepoForPerf>();
        TraceEngine engine(repo);
        const int count = 1000;
        QElapsedTimer timer;

        timer.start();
        for (int i = 0; i < count; ++i) {
            QString traceId = engine.startTransaction(QString("Transaction_%1").arg(i));
            engine.recordLayerSpan(traceId, "op", "Mobile App", "success", 10);
            engine.recordLayerSpan(traceId, "op", "API Layer", "success", 5);
            engine.recordLayerSpan(traceId, "op", "SOME/IP", "success", 3);
            engine.completeTransaction(traceId);
        }
        qint64 elapsed = timer.elapsed();

        double tps = (count * 1000.0) / elapsed;
        qDebug() << "Transaction throughput:" << tps << "traces/sec (" << elapsed << "ms for" << count << ")";
        QVERIFY2(elapsed < 10000, "Transaction throughput too low (> 10s for 1K traces with 3 spans each)");
    }

    void testPayloadSerializationPerf() {
        QJsonObject payload;
        payload["service"] = "speed_service";
        payload["method"] = "getVehicleSpeed";
        payload["parameters"] = QJsonObject{{"unit", "km/h"}, {"precision", 2}};
        payload["timestamp"] = QDateTime::currentMSecsSinceEpoch();

        const int count = 50000;
        QElapsedTimer timer;

        timer.start();
        for (int i = 0; i < count; ++i) {
            QJsonDocument(payload).toJson(QJsonDocument::Compact);
        }
        qint64 elapsed = timer.elapsed();

        double opsPerSec = (count * 1000.0) / elapsed;
        qDebug() << "JSON serialization:" << opsPerSec << "ops/sec (" << elapsed << "ms for" << count << ")";
        QVERIFY2(elapsed < 5000, "JSON serialization too slow (> 5s for 50K)");
    }
};

QTEST_MAIN(TestTraceThroughput)
#include "test_trace_throughput.moc"
