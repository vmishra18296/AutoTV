#include "span.h"
#include "trace_id_generator.h"

namespace AutoTV {

SpanBuilder::SpanBuilder(const QString& traceId, const QString& operationName, LayerType layer) {
    m_span.traceId = traceId;
    m_span.spanId = TraceIdGenerator::instance().generateSpanId();
    m_span.operationName = operationName;
    m_span.layer = layer;
    m_span.status = EventStatus::Success;
    m_span.startTime = QDateTime::currentDateTimeUtc();
    m_timer.start();
}

SpanBuilder::~SpanBuilder() {
    if (!m_finished) {
        (void)finish();
    }
}

SpanBuilder& SpanBuilder::setParentSpanId(const QString& parentId) {
    m_span.parentSpanId = parentId;
    return *this;
}

SpanBuilder& SpanBuilder::setRequestPayload(const QJsonObject& payload) {
    m_span.requestPayload = payload;
    return *this;
}

SpanBuilder& SpanBuilder::setResponsePayload(const QJsonObject& payload) {
    m_span.responsePayload = payload;
    return *this;
}

SpanBuilder& SpanBuilder::setMetadata(const QString& key, const QJsonValue& value) {
    m_span.metadata[key] = value;
    return *this;
}

SpanBuilder& SpanBuilder::addEvent(const QString& name, const QJsonObject& attributes) {
    QJsonObject event;
    event["name"] = name;
    event["timestamp"] = QDateTime::currentDateTimeUtc().toString(Qt::ISODateWithMs);
    if (!attributes.isEmpty()) {
        event["attributes"] = attributes;
    }
    m_span.events.append(event);
    return *this;
}

SpanBuilder& SpanBuilder::setStatus(EventStatus status) {
    m_span.status = status;
    return *this;
}

SpanBuilder& SpanBuilder::setError(const QString& message) {
    m_span.status = EventStatus::Failure;
    m_span.errorMessage = message;
    return *this;
}

Span SpanBuilder::finish() {
    if (!m_finished) {
        m_span.endTime = QDateTime::currentDateTimeUtc();
        m_span.latencyMs = m_timer.elapsed();
        m_finished = true;
    }
    return m_span;
}

} // namespace AutoTV
