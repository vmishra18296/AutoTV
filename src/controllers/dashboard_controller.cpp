#include "dashboard_controller.h"

namespace AutoTV {

DashboardController::DashboardController(std::shared_ptr<ITraceRepository> traceRepo,
                                         std::shared_ptr<IApiHealthRepository> healthRepo,
                                         QObject* parent)
    : QObject(parent), m_traceRepo(std::move(traceRepo)), m_healthRepo(std::move(healthRepo)) {
    refresh();
}

void DashboardController::refresh() {
    // Update latencies
    auto latencies = m_traceRepo->getLayerLatencies();
    m_latencies = QJsonArray();
    for (const auto& l : latencies) {
        m_latencies.append(l.toJson());
    }

    // Update topology
    auto edges = m_healthRepo->getTopologyEdges();
    m_topologyEdges = QJsonArray();
    for (const auto& e : edges) {
        m_topologyEdges.append(e.toJson());
    }

    emit latenciesChanged();
    emit serviceHealthChanged();
    emit topologyChanged();
}

QJsonArray DashboardController::getLatencyHeatmapData(int hours) {
    QJsonArray heatmap;

    // Generate heatmap data for each layer over the time window
    const std::vector<LayerType> layers = {
        LayerType::MobileApp, LayerType::ApiLayer, LayerType::Middleware,
        LayerType::VehicleHAL, LayerType::SOMEIP, LayerType::GatewayECU,
        LayerType::CAN_CANFD, LayerType::InstrumentCluster
    };

    QDateTime end = QDateTime::currentDateTimeUtc();
    QDateTime start = end.addSecs(-hours * 3600);

    for (const auto& layer : layers) {
        auto timeSeries = m_traceRepo->getLatencyTimeSeries(layer, start, end);

        QJsonObject layerData;
        layerData["layer"] = layerTypeToString(layer);

        QJsonArray values;
        for (auto val : timeSeries) {
            values.append(val);
        }
        layerData["values"] = values;
        layerData["count"] = static_cast<int>(timeSeries.size());

        if (!timeSeries.empty()) {
            qint64 sum = 0;
            for (auto v : timeSeries) sum += v;
            layerData["avgMs"] = sum / static_cast<qint64>(timeSeries.size());
            layerData["maxMs"] = *std::max_element(timeSeries.begin(), timeSeries.end());
        }

        heatmap.append(layerData);
    }

    return heatmap;
}

QJsonObject DashboardController::getLayerDetail(const QString& layerName) {
    QJsonObject detail;
    detail["layer"] = layerName;

    auto metrics = m_healthRepo->getMetricsByLayer(stringToLayerType(layerName));
    QJsonArray metricsArr;
    for (const auto& m : metrics) {
        metricsArr.append(m.toJson());
    }
    detail["metrics"] = metricsArr;
    detail["endpointCount"] = static_cast<int>(metrics.size());

    return detail;
}

QJsonArray DashboardController::getTopologyNodes() {
    QJsonArray nodes;
    const std::vector<LayerType> layers = {
        LayerType::MobileApp, LayerType::ApiLayer, LayerType::Middleware,
        LayerType::VehicleHAL, LayerType::SOMEIP, LayerType::GatewayECU,
        LayerType::CAN_CANFD, LayerType::InstrumentCluster
    };

    for (size_t i = 0; i < layers.size(); ++i) {
        QJsonObject node;
        node["id"] = layerTypeToString(layers[i]);
        node["label"] = layerTypeToString(layers[i]);
        node["order"] = static_cast<int>(i);
        nodes.append(node);
    }
    return nodes;
}

} // namespace AutoTV
