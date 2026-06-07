#pragma once

#include <QString>
#include <QUuid>
#include <QRandomGenerator>
#include <array>
#include <mutex>

namespace AutoTV {

/**
 * @brief Generates unique trace IDs following OpenTelemetry W3C Trace Context format
 * TraceID: 32 hex chars (128-bit)
 * SpanID: 16 hex chars (64-bit)
 */
class TraceIdGenerator {
public:
    static TraceIdGenerator& instance();

    /**
     * @brief Generate a new 128-bit trace ID (32 hex characters)
     */
    [[nodiscard]] QString generateTraceId();

    /**
     * @brief Generate a new 64-bit span ID (16 hex characters)
     */
    [[nodiscard]] QString generateSpanId();

    /**
     * @brief Generate a session ID (UUID v4 format)
     */
    [[nodiscard]] QString generateSessionId();

private:
    TraceIdGenerator() = default;
    std::mutex m_mutex;
};

} // namespace AutoTV
