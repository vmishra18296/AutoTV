#include "api_health_repository.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QJsonDocument>
#include "../../core/logging/structured_logger.h"

namespace AutoTV {

ApiHealthRepository::ApiHealthRepository(const QString& connectionName)
    : m_connectionName(connectionName) {}

bool ApiHealthRepository::saveMetric(const ApiHealthMetric& metric) {
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery query(db);
    query.prepare(R"(
        INSERT INTO api_health_metrics (endpoint_id, endpoint_name, layer, total_requests,
            success_count, failure_count, timeout_count, retry_count, success_rate,
            avg_latency_ms, p50_latency_ms, p95_latency_ms, p99_latency_ms, max_latency_ms,
            window_start, window_end)
        VALUES (:endpoint_id, :endpoint_name, :layer, :total_requests,
            :success_count, :failure_count, :timeout_count, :retry_count, :success_rate,
            :avg_latency_ms, :p50_latency_ms, :p95_latency_ms, :p99_latency_ms, :max_latency_ms,
            :window_start, :window_end)
    )");

    query.bindValue(":endpoint_id", metric.endpointId);
    query.bindValue(":endpoint_name", metric.endpointName);
    query.bindValue(":layer", layerTypeToString(metric.layer));
    query.bindValue(":total_requests", metric.totalRequests);
    query.bindValue(":success_count", metric.successCount);
    query.bindValue(":failure_count", metric.failureCount);
    query.bindValue(":timeout_count", metric.timeoutCount);
    query.bindValue(":retry_count", metric.retryCount);
    query.bindValue(":success_rate", metric.successRate);
    query.bindValue(":avg_latency_ms", metric.avgLatencyMs);
    query.bindValue(":p50_latency_ms", static_cast<qint64>(0));
    query.bindValue(":p95_latency_ms", static_cast<qint64>(0));
    query.bindValue(":p99_latency_ms", metric.p99LatencyMs);
    query.bindValue(":max_latency_ms", static_cast<qint64>(0));
    query.bindValue(":window_start", metric.windowStart);
    query.bindValue(":window_end", metric.windowEnd);

    return query.exec();
}

std::vector<ApiHealthMetric> ApiHealthRepository::getMetricsByLayer(LayerType layer) {
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery query(db);
    query.prepare("SELECT * FROM api_health_metrics WHERE layer = :layer ORDER BY last_updated DESC");
    query.bindValue(":layer", layerTypeToString(layer));

    std::vector<ApiHealthMetric> metrics;
    if (query.exec()) {
        while (query.next()) {
            ApiHealthMetric m;
            m.endpointId = query.value("endpoint_id").toString();
            m.endpointName = query.value("endpoint_name").toString();
            m.layer = stringToLayerType(query.value("layer").toString());
            m.totalRequests = query.value("total_requests").toInt();
            m.successCount = query.value("success_count").toInt();
            m.failureCount = query.value("failure_count").toInt();
            m.timeoutCount = query.value("timeout_count").toInt();
            m.successRate = query.value("success_rate").toDouble();
            m.avgLatencyMs = query.value("avg_latency_ms").toLongLong();
            m.p99LatencyMs = query.value("p99_latency_ms").toLongLong();
            metrics.push_back(m);
        }
    }
    return metrics;
}

std::vector<ApiHealthMetric> ApiHealthRepository::getAllCurrentMetrics() {
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery query(db);
    query.exec("SELECT * FROM api_health_metrics ORDER BY last_updated DESC LIMIT 100");

    std::vector<ApiHealthMetric> metrics;
    while (query.next()) {
        ApiHealthMetric m;
        m.endpointId = query.value("endpoint_id").toString();
        m.endpointName = query.value("endpoint_name").toString();
        m.layer = stringToLayerType(query.value("layer").toString());
        m.totalRequests = query.value("total_requests").toInt();
        m.successRate = query.value("success_rate").toDouble();
        m.avgLatencyMs = query.value("avg_latency_ms").toLongLong();
        metrics.push_back(m);
    }
    return metrics;
}

std::optional<ApiHealthMetric> ApiHealthRepository::getMetricByEndpoint(const QString& endpointId) {
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery query(db);
    query.prepare("SELECT * FROM api_health_metrics WHERE endpoint_id = :id ORDER BY last_updated DESC LIMIT 1");
    query.bindValue(":id", endpointId);

    if (query.exec() && query.next()) {
        ApiHealthMetric m;
        m.endpointId = query.value("endpoint_id").toString();
        m.endpointName = query.value("endpoint_name").toString();
        m.layer = stringToLayerType(query.value("layer").toString());
        m.totalRequests = query.value("total_requests").toInt();
        m.successRate = query.value("success_rate").toDouble();
        m.avgLatencyMs = query.value("avg_latency_ms").toLongLong();
        return m;
    }
    return std::nullopt;
}

bool ApiHealthRepository::saveServiceHealth(const ServiceHealth& health) {
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery query(db);
    query.prepare(R"(
        INSERT INTO service_topology (source_service_id, target_service_id, source_layer, target_layer)
        VALUES (:id, :id, :layer, :layer)
        ON CONFLICT (source_service_id, target_service_id) DO NOTHING
    )");
    query.bindValue(":id", health.serviceId);
    query.bindValue(":layer", layerTypeToString(health.layer));
    return query.exec();
}

std::vector<ServiceHealth> ApiHealthRepository::getAllServiceHealth() {
    // Aggregated from spans data
    return {};
}

bool ApiHealthRepository::saveTopologyEdge(const TopologyEdge& edge) {
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery query(db);
    query.prepare(R"(
        INSERT INTO service_topology (source_service_id, target_service_id, source_layer,
            target_layer, request_count, error_rate, avg_latency_ms)
        VALUES (:src, :tgt, :src_layer, :tgt_layer, :req_count, :err_rate, :avg_lat)
        ON CONFLICT (source_service_id, target_service_id) DO UPDATE SET
            request_count = EXCLUDED.request_count,
            error_rate = EXCLUDED.error_rate,
            avg_latency_ms = EXCLUDED.avg_latency_ms,
            last_updated = NOW()
    )");
    query.bindValue(":src", edge.sourceServiceId);
    query.bindValue(":tgt", edge.targetServiceId);
    query.bindValue(":src_layer", layerTypeToString(edge.sourceLayer));
    query.bindValue(":tgt_layer", layerTypeToString(edge.targetLayer));
    query.bindValue(":req_count", edge.requestCount);
    query.bindValue(":err_rate", edge.errorRate);
    query.bindValue(":avg_lat", edge.avgLatencyMs);
    return query.exec();
}

std::vector<TopologyEdge> ApiHealthRepository::getTopologyEdges() {
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery query(db);
    query.exec("SELECT * FROM service_topology ORDER BY last_updated DESC");

    std::vector<TopologyEdge> edges;
    while (query.next()) {
        TopologyEdge e;
        e.sourceServiceId = query.value("source_service_id").toString();
        e.targetServiceId = query.value("target_service_id").toString();
        e.sourceLayer = stringToLayerType(query.value("source_layer").toString());
        e.targetLayer = stringToLayerType(query.value("target_layer").toString());
        e.requestCount = query.value("request_count").toInt();
        e.errorRate = query.value("error_rate").toDouble();
        e.avgLatencyMs = query.value("avg_latency_ms").toLongLong();
        edges.push_back(e);
    }
    return edges;
}

} // namespace AutoTV
