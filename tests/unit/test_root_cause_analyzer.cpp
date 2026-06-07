#include <QtTest>
#include "services/rca_engine/root_cause_analyzer.h"
#include "core/models/trace_models.h"

using namespace AutoTV;

class MockTraceRepoForRCA : public ITraceRepository {
public:
    std::map<QString, Trace> traces;

    bool saveTrace(const Trace& t) override { traces[t.traceId] = t; return true; }
    std::optional<Trace> getTraceById(const QString& id) override {
        auto it = traces.find(id);
        return it != traces.end() ? std::optional(it->second) : std::nullopt;
    }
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

class TestRootCauseAnalyzer : public QObject {
    Q_OBJECT

private slots:
    void testAnalyzeTraceWithSingleFailure() {
        auto repo = std::make_shared<MockTraceRepoForRCA>();

        Trace trace;
        trace.traceId = "test_trace_1";
        trace.overallStatus = EventStatus::Failure;

        Span s1; s1.spanId = "s1"; s1.traceId = trace.traceId;
        s1.layer = LayerType::MobileApp; s1.status = EventStatus::Success;
        s1.operationName = "sendRequest";

        Span s2; s2.spanId = "s2"; s2.traceId = trace.traceId;
        s2.layer = LayerType::ApiLayer; s2.status = EventStatus::Success;
        s2.operationName = "routeRequest";

        Span s3; s3.spanId = "s3"; s3.traceId = trace.traceId;
        s3.layer = LayerType::Middleware; s3.status = EventStatus::Failure;
        s3.operationName = "processMessage"; s3.errorMessage = "Service unavailable";

        trace.spans = {s1, s2, s3};
        repo->saveTrace(trace);

        RootCauseAnalyzer analyzer(repo);
        auto result = analyzer.analyzeTrace("test_trace_1");

        QCOMPARE(result["rootCauseLayer"].toString(), "Middleware");
        QCOMPARE(result["errorMessage"].toString(), "Service unavailable");
        QVERIFY(result["confidence"].toDouble() > 0.0);
    }

    void testAnalyzeTraceWithCascadingFailure() {
        auto repo = std::make_shared<MockTraceRepoForRCA>();

        Trace trace;
        trace.traceId = "cascade_trace";
        trace.overallStatus = EventStatus::Failure;

        Span s1; s1.spanId = "s1"; s1.traceId = trace.traceId;
        s1.layer = LayerType::GatewayECU; s1.status = EventStatus::Timeout;
        s1.operationName = "forwardCAN"; s1.errorMessage = "CAN bus timeout";

        Span s2; s2.spanId = "s2"; s2.traceId = trace.traceId;
        s2.parentSpanId = "s1";
        s2.layer = LayerType::CAN_CANFD; s2.status = EventStatus::Failure;
        s2.operationName = "writeFrame"; s2.errorMessage = "Bus off";

        Span s3; s3.spanId = "s3"; s3.traceId = trace.traceId;
        s3.parentSpanId = "s2";
        s3.layer = LayerType::InstrumentCluster; s3.status = EventStatus::Failure;
        s3.operationName = "updateDisplay"; s3.errorMessage = "No data received";

        trace.spans = {s1, s2, s3};
        repo->saveTrace(trace);

        RootCauseAnalyzer analyzer(repo);
        auto result = analyzer.analyzeTrace("cascade_trace");

        // Root cause should be the Gateway ECU (first failure without failed parent)
        QCOMPARE(result["rootCauseLayer"].toString(), "Gateway ECU");
        QVERIFY(result["confidence"].toDouble() >= 0.5);
    }

    void testAnalyzeNonExistentTrace() {
        auto repo = std::make_shared<MockTraceRepoForRCA>();
        RootCauseAnalyzer analyzer(repo);

        auto result = analyzer.analyzeTrace("nonexistent");
        QVERIFY(result.contains("error"));
    }

    void testRecommendationForTimeout() {
        auto repo = std::make_shared<MockTraceRepoForRCA>();

        Trace trace;
        trace.traceId = "timeout_trace";
        trace.overallStatus = EventStatus::Timeout;

        Span s1; s1.spanId = "s1"; s1.traceId = trace.traceId;
        s1.layer = LayerType::SOMEIP; s1.status = EventStatus::Timeout;
        s1.operationName = "serviceCall"; s1.errorMessage = "Timeout after 5000ms";

        trace.spans = {s1};
        repo->saveTrace(trace);

        RootCauseAnalyzer analyzer(repo);
        auto result = analyzer.analyzeTrace("timeout_trace");

        QVERIFY(result["recommendation"].toString().contains("Timeout"));
        QVERIFY(result["recommendation"].toString().contains("SOME/IP"));
    }
};

QTEST_MAIN(TestRootCauseAnalyzer)
#include "test_root_cause_analyzer.moc"
