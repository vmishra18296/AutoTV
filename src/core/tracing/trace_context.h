#pragma once

#include <QString>
#include <QJsonObject>
#include <QDateTime>
#include <optional>
#include "../models/layer_types.h"

namespace AutoTV {

/**
 * @brief Propagation context for distributed tracing
 * Carries trace correlation data across layer boundaries
 */
class TraceContext {
public:
    TraceContext() = default;
    explicit TraceContext(const QString& traceId, const QString& parentSpanId = {});

    [[nodiscard]] QString traceId() const { return m_traceId; }
    [[nodiscard]] QString parentSpanId() const { return m_parentSpanId; }
    [[nodiscard]] QString sessionId() const { return m_sessionId; }
    [[nodiscard]] QJsonObject baggage() const { return m_baggage; }

    void setTraceId(const QString& id) { m_traceId = id; }
    void setParentSpanId(const QString& id) { m_parentSpanId = id; }
    void setSessionId(const QString& id) { m_sessionId = id; }
    void addBaggage(const QString& key, const QString& value);

    /**
     * @brief Serialize to W3C traceparent header format
     */
    [[nodiscard]] QString toTraceParent() const;

    /**
     * @brief Deserialize from W3C traceparent header
     */
    static std::optional<TraceContext> fromTraceParent(const QString& header);

    [[nodiscard]] QJsonObject toJson() const;
    static TraceContext fromJson(const QJsonObject& json);

private:
    QString m_traceId;
    QString m_parentSpanId;
    QString m_sessionId;
    QJsonObject m_baggage;
};

} // namespace AutoTV
