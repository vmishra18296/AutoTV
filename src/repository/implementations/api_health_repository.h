#pragma once

#include "../interfaces/i_api_health_repository.h"
#include <QSqlDatabase>

namespace AutoTV {

class ApiHealthRepository : public IApiHealthRepository {
public:
    explicit ApiHealthRepository(const QString& connectionName = "autotv_main");

    bool saveMetric(const ApiHealthMetric& metric) override;
    std::vector<ApiHealthMetric> getMetricsByLayer(LayerType layer) override;
    std::vector<ApiHealthMetric> getAllCurrentMetrics() override;
    std::optional<ApiHealthMetric> getMetricByEndpoint(const QString& endpointId) override;

    bool saveServiceHealth(const ServiceHealth& health) override;
    std::vector<ServiceHealth> getAllServiceHealth() override;

    bool saveTopologyEdge(const TopologyEdge& edge) override;
    std::vector<TopologyEdge> getTopologyEdges() override;

private:
    QString m_connectionName;
};

} // namespace AutoTV
