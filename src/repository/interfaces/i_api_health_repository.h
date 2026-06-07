#pragma once

#include <vector>
#include <optional>
#include "../../core/models/api_health_models.h"

namespace AutoTV {

/**
 * @brief Repository interface for API health metrics
 */
class IApiHealthRepository {
public:
    virtual ~IApiHealthRepository() = default;

    virtual bool saveMetric(const ApiHealthMetric& metric) = 0;
    virtual std::vector<ApiHealthMetric> getMetricsByLayer(LayerType layer) = 0;
    virtual std::vector<ApiHealthMetric> getAllCurrentMetrics() = 0;
    virtual std::optional<ApiHealthMetric> getMetricByEndpoint(const QString& endpointId) = 0;

    virtual bool saveServiceHealth(const ServiceHealth& health) = 0;
    virtual std::vector<ServiceHealth> getAllServiceHealth() = 0;

    virtual bool saveTopologyEdge(const TopologyEdge& edge) = 0;
    virtual std::vector<TopologyEdge> getTopologyEdges() = 0;
};

} // namespace AutoTV
