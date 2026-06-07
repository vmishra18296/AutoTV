#pragma once

#include <QString>
#include <QDateTime>
#include <QJsonObject>
#include <vector>
#include "layer_types.h"

namespace AutoTV {

/**
 * @brief API health metrics for a specific endpoint/layer
 */
struct ApiHealthMetric {
    QString endpointId;
    QString endpointName;
    LayerType layer;
    int totalRequests{0};
    int successCount{0};
    int failureCount{0};
    int timeoutCount{0};
    int retryCount{0};
    double successRate{0.0};
    qint64 avgLatencyMs{0};
    qint64 p99LatencyMs{0};
    QDateTime lastUpdated;
    QDateTime windowStart;
    QDateTime windowEnd;

    [[nodiscard]] QJsonObject toJson() const;
    static ApiHealthMetric fromJson(const QJsonObject& json);
};

/**
 * @brief Service health status
 */
struct ServiceHealth {
    QString serviceId;
    QString serviceName;
    LayerType layer;
    enum class Status { Healthy, Degraded, Down, Unknown } status;
    double uptime{0.0};
    int activeConnections{0};
    qint64 avgResponseTimeMs{0};
    QDateTime lastChecked;

    [[nodiscard]] QJsonObject toJson() const;
    [[nodiscard]] bool isHealthy() const { return status == Status::Healthy; }
};

/**
 * @brief Service topology connection
 */
struct TopologyEdge {
    QString sourceServiceId;
    QString targetServiceId;
    LayerType sourceLayer;
    LayerType targetLayer;
    int requestCount{0};
    double errorRate{0.0};
    qint64 avgLatencyMs{0};

    [[nodiscard]] QJsonObject toJson() const;
};

} // namespace AutoTV
