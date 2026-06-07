#include <QtTest>
#include "core/tracing/trace_context.h"

using namespace AutoTV;

class TestTraceContext : public QObject {
    Q_OBJECT

private slots:
    void testToTraceParent() {
        TraceContext ctx("abcdef1234567890abcdef1234567890", "1234567890abcdef");
        auto header = ctx.toTraceParent();
        QCOMPARE(header, "00-abcdef1234567890abcdef1234567890-1234567890abcdef-01");
    }

    void testFromTraceParent() {
        auto ctx = TraceContext::fromTraceParent("00-abcdef1234567890abcdef1234567890-1234567890abcdef-01");
        QVERIFY(ctx.has_value());
        QCOMPARE(ctx->traceId(), "abcdef1234567890abcdef1234567890");
        QCOMPARE(ctx->parentSpanId(), "1234567890abcdef");
    }

    void testFromTraceParentInvalid() {
        auto ctx = TraceContext::fromTraceParent("invalid-header");
        QVERIFY(!ctx.has_value());
    }

    void testBaggage() {
        TraceContext ctx("trace123");
        ctx.addBaggage("vehicleId", "VIN123");
        ctx.addBaggage("ecuType", "IVI");

        auto baggage = ctx.baggage();
        QCOMPARE(baggage["vehicleId"].toString(), "VIN123");
        QCOMPARE(baggage["ecuType"].toString(), "IVI");
    }

    void testJsonSerialization() {
        TraceContext ctx("trace_json_test", "parent_span");
        ctx.setSessionId("session_abc");
        ctx.addBaggage("key", "value");

        auto json = ctx.toJson();
        auto restored = TraceContext::fromJson(json);

        QCOMPARE(restored.traceId(), "trace_json_test");
        QCOMPARE(restored.parentSpanId(), "parent_span");
        QCOMPARE(restored.sessionId(), "session_abc");
    }
};

QTEST_MAIN(TestTraceContext)
#include "test_trace_context.moc"
