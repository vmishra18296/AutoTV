#pragma once

#include <QObject>
#include <QJsonArray>
#include <QJsonObject>
#include <QQmlEngine>
#include <memory>
#include "../repository/interfaces/i_api_health_repository.h"
#include "../repository/interfaces/i_trace_repository.h"

namespace AutoTV {

/**
 * @brief ViewModel for API Health and Latency dashboards
 */
class DashboardController : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Created in C++")
    Q_PROPERTY(QJsonArray layerLatencies READ layerLatencies NOTIFY latenciesChanged)
    Q_PROPERTY(QJsonArray serviceHealth READ serviceHealth NOTIFY serviceHealthChanged)
    Q_PROPERTY(QJsonArray topologyEdges READ topologyEdges NOTIFY topologyChanged)

public:
    explicit DashboardController(std::shared_ptr<ITraceRepository> traceRepo,
                                 std::shared_ptr<IApiHealthRepository> healthRepo,
                                 QObject* parent = nullptr);

    [[nodiscard]] QJsonArray layerLatencies() const { return m_latencies; }
    [[nodiscard]] QJsonArray serviceHealth() const { return m_serviceHealth; }
    [[nodiscard]] QJsonArray topologyEdges() const { return m_topologyEdges; }

    Q_INVOKABLE void refresh();
    Q_INVOKABLE QJsonArray getLatencyHeatmapData(int hours = 24);
    Q_INVOKABLE QJsonObject getLayerDetail(const QString& layerName);
    Q_INVOKABLE QJsonArray getTopologyNodes();

signals:
    void latenciesChanged();
    void serviceHealthChanged();
    void topologyChanged();

private:
    std::shared_ptr<ITraceRepository> m_traceRepo;
    std::shared_ptr<IApiHealthRepository> m_healthRepo;
    QJsonArray m_latencies;
    QJsonArray m_serviceHealth;
    QJsonArray m_topologyEdges;
};

} // namespace AutoTV
