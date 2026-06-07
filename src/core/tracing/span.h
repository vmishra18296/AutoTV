#pragma once

#include <QString>
#include <QDateTime>
#include <QJsonObject>
#include <QElapsedTimer>
#include <functional>
#include "../models/trace_models.h"
#include "../models/layer_types.h"

namespace AutoTV {

/**
 * @brief RAII span builder for automatic latency measurement
 */
class SpanBuilder {
public:
    SpanBuilder(const QString& traceId, const QString& operationName, LayerType layer);
    ~SpanBuilder();

    SpanBuilder& setParentSpanId(const QString& parentId);
    SpanBuilder& setRequestPayload(const QJsonObject& payload);
    SpanBuilder& setResponsePayload(const QJsonObject& payload);
    SpanBuilder& setMetadata(const QString& key, const QJsonValue& value);
    SpanBuilder& addEvent(const QString& name, const QJsonObject& attributes = {});
    SpanBuilder& setStatus(EventStatus status);
    SpanBuilder& setError(const QString& message);

    /**
     * @brief Finish the span and return the completed Span object
     */
    [[nodiscard]] Span finish();

    /**
     * @brief Get the span ID for propagation to child spans
     */
    [[nodiscard]] QString spanId() const { return m_span.spanId; }

private:
    Span m_span;
    QElapsedTimer m_timer;
    bool m_finished{false};
};

} // namespace AutoTV
