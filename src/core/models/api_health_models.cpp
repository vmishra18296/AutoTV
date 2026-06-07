#include "api_health_models.h"

namespace AutoTV {

QJsonObject ApiHealthMetric::toJson() const {
    QJsonObject obj;
    obj["endpointId"] = endpointId;
    obj["endpointName"] = endpointName;
    obj["layer"] = layerTypeToString(layer);
    obj["totalRequests"] = totalRequests;
    obj["successCount"] = successCount;
    obj["failureCount"] = failureCount;
    obj["timeoutCount"] = timeoutCount;
    obj["retryCount"] = retryCount;
    obj["successRate"] = successRate;
    obj["avgLatencyMs"] = avgLatencyMs;
    obj["p99LatencyMs"] = p99LatencyMs;
    obj["lastUpdated"] = lastUpdated.toString(Qt::ISODateWithMs);
    obj["windowStart"] = windowStart.toString(Qt::ISODateWithMs);
    obj["windowEnd"] = windowEnd.toString(Qt::ISODateWithMs);
    return obj;
}

ApiHealthMetric ApiHealthMetric::fromJson(const QJsonObject& json) {
    ApiHealthMetric metric;
    metric.endpointId = json["endpointId"].toString();
    metric.endpointName = json["endpointName"].toString();
    metric.layer = stringToLayerType(json["layer"].toString());
    metric.totalRequests = json["totalRequests"].toInt();
    metric.successCount = json["successCount"].toInt();
    metric.failureCount = json["failureCount"].toInt();
    metric.timeoutCount = json["timeoutCount"].toInt();
    metric.retryCount = json["retryCount"].toInt();
    metric.successRate = json["successRate"].toDouble();
    metric.avgLatencyMs = json["avgLatencyMs"].toInteger();
    metric.p99LatencyMs = json["p99LatencyMs"].toInteger();
    metric.lastUpdated = QDateTime::fromString(json["lastUpdated"].toString(), Qt::ISODateWithMs);
    metric.windowStart = QDateTime::fromString(json["windowStart"].toString(), Qt::ISODateWithMs);
    metric.windowEnd = QDateTime::fromString(json["windowEnd"].toString(), Qt::ISODateWithMs);
    return metric;
}

QJsonObject ServiceHealth::toJson() const {
    QJsonObject obj;
    obj["serviceId"] = serviceId;
    obj["serviceName"] = serviceName;
    obj["layer"] = layerTypeToString(layer);
    QString statusStr;
    switch (status) {
        case Status::Healthy: statusStr = "healthy"; break;
        case Status::Degraded: statusStr = "degraded"; break;
        case Status::Down: statusStr = "down"; break;
        case Status::Unknown: statusStr = "unknown"; break;
    }
    obj["status"] = statusStr;
    obj["uptime"] = uptime;
    obj["activeConnections"] = activeConnections;
    obj["avgResponseTimeMs"] = avgResponseTimeMs;
    obj["lastChecked"] = lastChecked.toString(Qt::ISODateWithMs);
    return obj;
}

QJsonObject TopologyEdge::toJson() const {
    QJsonObject obj;
    obj["sourceServiceId"] = sourceServiceId;
    obj["targetServiceId"] = targetServiceId;
    obj["sourceLayer"] = layerTypeToString(sourceLayer);
    obj["targetLayer"] = layerTypeToString(targetLayer);
    obj["requestCount"] = requestCount;
    obj["errorRate"] = errorRate;
    obj["avgLatencyMs"] = avgLatencyMs;
    return obj;
}

} // namespace AutoTV
