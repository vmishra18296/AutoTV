#pragma once

#include <QString>
#include <QDateTime>
#include <QJsonObject>
#include <QJsonArray>
#include <QUuid>
#include <vector>
#include <optional>
#include <chrono>

#include "layer_types.h"

namespace AutoTV {

/**
 * @brief Represents a single span within a distributed trace
 * A span captures a unit of work within a specific layer
 */
struct Span {
    QString spanId;
    QString traceId;
    QString parentSpanId;
    QString operationName;
    LayerType layer;
    EventStatus status;
    QDateTime startTime;
    QDateTime endTime;
    qint64 latencyMs{0};
    QJsonObject requestPayload;
    QJsonObject responsePayload;
    QJsonObject metadata;
    QJsonArray events;
    QString errorMessage;
    int retryCount{0};

    [[nodiscard]] QJsonObject toJson() const;
    static Span fromJson(const QJsonObject& json);
    [[nodiscard]] bool isError() const {
        return status == EventStatus::Failure ||
               status == EventStatus::Crash ||
               status == EventStatus::Timeout;
    }
};

/**
 * @brief Represents a complete distributed trace across all layers
 * Contains all spans from IVI to Instrument Cluster
 */
struct Trace {
    QString traceId;
    QString sessionId;
    QString transactionName;
    QDateTime startTime;
    QDateTime endTime;
    qint64 totalLatencyMs{0};
    EventStatus overallStatus;
    std::vector<Span> spans;
    QJsonObject context;

    [[nodiscard]] QJsonObject toJson() const;
    static Trace fromJson(const QJsonObject& json);
    [[nodiscard]] std::optional<Span> findSpanByLayer(LayerType layer) const;
    [[nodiscard]] std::vector<Span> getErrorSpans() const;
    [[nodiscard]] bool hasErrors() const;
};

/**
 * @brief Trace summary for dashboard display
 */
struct TraceSummary {
    QString traceId;
    QString transactionName;
    QDateTime timestamp;
    qint64 totalLatencyMs;
    EventStatus status;
    int spanCount;
    int errorCount;
    QString rootCause;

    [[nodiscard]] QJsonObject toJson() const;
};

/**
 * @brief Latency measurement per layer
 */
struct LayerLatency {
    LayerType layer;
    qint64 avgLatencyMs;
    qint64 p50LatencyMs;
    qint64 p95LatencyMs;
    qint64 p99LatencyMs;
    qint64 maxLatencyMs;
    int sampleCount;

    [[nodiscard]] QJsonObject toJson() const;
};

} // namespace AutoTV
