#include "trace_context.h"

namespace AutoTV {

TraceContext::TraceContext(const QString& traceId, const QString& parentSpanId)
    : m_traceId(traceId), m_parentSpanId(parentSpanId) {}

void TraceContext::addBaggage(const QString& key, const QString& value) {
    m_baggage[key] = value;
}

QString TraceContext::toTraceParent() const {
    // W3C Trace Context format: version-traceid-parentid-flags
    QString parentId = m_parentSpanId.isEmpty() ? QString(16, '0') : m_parentSpanId;
    return QString("00-%1-%2-01").arg(m_traceId, parentId);
}

std::optional<TraceContext> TraceContext::fromTraceParent(const QString& header) {
    auto parts = header.split('-');
    if (parts.size() != 4) {
        return std::nullopt;
    }
    if (parts[0] != "00") {
        return std::nullopt;
    }

    TraceContext ctx;
    ctx.m_traceId = parts[1];
    ctx.m_parentSpanId = parts[2];
    return ctx;
}

QJsonObject TraceContext::toJson() const {
    QJsonObject obj;
    obj["traceId"] = m_traceId;
    obj["parentSpanId"] = m_parentSpanId;
    obj["sessionId"] = m_sessionId;
    obj["baggage"] = m_baggage;
    return obj;
}

TraceContext TraceContext::fromJson(const QJsonObject& json) {
    TraceContext ctx;
    ctx.m_traceId = json["traceId"].toString();
    ctx.m_parentSpanId = json["parentSpanId"].toString();
    ctx.m_sessionId = json["sessionId"].toString();
    ctx.m_baggage = json["baggage"].toObject();
    return ctx;
}

} // namespace AutoTV
