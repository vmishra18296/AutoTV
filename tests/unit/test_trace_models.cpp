#include <QtTest>
#include "core/models/trace_models.h"
#include "core/models/layer_types.h"

using namespace AutoTV;

class TestTraceModels : public QObject {
    Q_OBJECT

private slots:
    void testSpanSerialization() {
        Span span;
        span.spanId = "abc123def456";
        span.traceId = "trace123456789abcdef0123456789ab";
        span.operationName = "processRequest";
        span.layer = LayerType::ApiLayer;
        span.status = EventStatus::Success;
        span.latencyMs = 42;
        span.startTime = QDateTime::fromString("2026-06-07T10:00:00.000Z", Qt::ISODateWithMs);
        span.endTime = QDateTime::fromString("2026-06-07T10:00:00.042Z", Qt::ISODateWithMs);

        QJsonObject json = span.toJson();
        QCOMPARE(json["spanId"].toString(), "abc123def456");
        QCOMPARE(json["layer"].toString(), "API Layer");
        QCOMPARE(json["status"].toString(), "success");
        QCOMPARE(json["latencyMs"].toInteger(), 42);
    }

    void testSpanDeserialization() {
        QJsonObject json;
        json["spanId"] = "span123";
        json["traceId"] = "trace456";
        json["operationName"] = "sendMessage";
        json["layer"] = "SOME/IP";
        json["status"] = "failure";
        json["latencyMs"] = 150;
        json["errorMessage"] = "Connection refused";
        json["retryCount"] = 3;

        Span span = Span::fromJson(json);
        QCOMPARE(span.spanId, "span123");
        QCOMPARE(span.layer, LayerType::SOMEIP);
        QCOMPARE(span.status, EventStatus::Failure);
        QCOMPARE(span.latencyMs, 150);
        QCOMPARE(span.errorMessage, "Connection refused");
        QCOMPARE(span.retryCount, 3);
    }

    void testSpanIsError() {
        Span span;
        span.status = EventStatus::Success;
        QVERIFY(!span.isError());

        span.status = EventStatus::Failure;
        QVERIFY(span.isError());

        span.status = EventStatus::Crash;
        QVERIFY(span.isError());

        span.status = EventStatus::Timeout;
        QVERIFY(span.isError());

        span.status = EventStatus::Retry;
        QVERIFY(!span.isError());
    }

    void testTraceSerialization() {
        Trace trace;
        trace.traceId = "trace_full_test";
        trace.sessionId = "session_001";
        trace.transactionName = "IVI_to_Cluster_Speed";
        trace.totalLatencyMs = 85;
        trace.overallStatus = EventStatus::Success;

        Span span1;
        span1.spanId = "s1"; span1.traceId = trace.traceId;
        span1.layer = LayerType::MobileApp; span1.status = EventStatus::Success;
        trace.spans.push_back(span1);

        Span span2;
        span2.spanId = "s2"; span2.traceId = trace.traceId;
        span2.layer = LayerType::InstrumentCluster; span2.status = EventStatus::Success;
        trace.spans.push_back(span2);

        QJsonObject json = trace.toJson();
        QCOMPARE(json["traceId"].toString(), "trace_full_test");
        QCOMPARE(json["spans"].toArray().size(), 2);
    }

    void testTraceGetErrorSpans() {
        Trace trace;
        Span s1; s1.status = EventStatus::Success; s1.layer = LayerType::MobileApp;
        Span s2; s2.status = EventStatus::Failure; s2.layer = LayerType::Middleware;
        Span s3; s3.status = EventStatus::Success; s3.layer = LayerType::GatewayECU;
        Span s4; s4.status = EventStatus::Timeout; s4.layer = LayerType::CAN_CANFD;

        trace.spans = {s1, s2, s3, s4};
        auto errors = trace.getErrorSpans();
        QCOMPARE(static_cast<int>(errors.size()), 2);
    }

    void testTraceFindSpanByLayer() {
        Trace trace;
        Span s1; s1.layer = LayerType::MobileApp; s1.operationName = "send";
        Span s2; s2.layer = LayerType::SOMEIP; s2.operationName = "route";
        trace.spans = {s1, s2};

        auto found = trace.findSpanByLayer(LayerType::SOMEIP);
        QVERIFY(found.has_value());
        QCOMPARE(found->operationName, "route");

        auto notFound = trace.findSpanByLayer(LayerType::GatewayECU);
        QVERIFY(!notFound.has_value());
    }

    void testLayerTypeConversions() {
        QCOMPARE(layerTypeToString(LayerType::MobileApp), "Mobile App");
        QCOMPARE(layerTypeToString(LayerType::SOMEIP), "SOME/IP");
        QCOMPARE(layerTypeToString(LayerType::CAN_CANFD), "CAN/CAN FD");

        QCOMPARE(stringToLayerType("Mobile App"), LayerType::MobileApp);
        QCOMPARE(stringToLayerType("SOME/IP"), LayerType::SOMEIP);
        QCOMPARE(stringToLayerType("CAN/CAN FD"), LayerType::CAN_CANFD);
    }

    void testEventStatusConversions() {
        QCOMPARE(eventStatusToString(EventStatus::Success), "success");
        QCOMPARE(eventStatusToString(EventStatus::Crash), "crash");

        QCOMPARE(stringToEventStatus("success"), EventStatus::Success);
        QCOMPARE(stringToEventStatus("crash"), EventStatus::Crash);
        QCOMPARE(stringToEventStatus("timeout"), EventStatus::Timeout);
    }
};

QTEST_MAIN(TestTraceModels)
#include "test_trace_models.moc"
