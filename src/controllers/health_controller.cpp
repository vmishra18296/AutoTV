#include "health_controller.h"

namespace AutoTV {

HealthController::HealthController(std::shared_ptr<ICrashRepository> crashRepo,
                                   AnomalyDetector* anomalyDetector,
                                   QObject* parent)
    : QObject(parent), m_crashRepo(std::move(crashRepo)), m_anomalyDetector(anomalyDetector) {

    connect(m_anomalyDetector, &AnomalyDetector::anomalyDetected,
            this, [this](const QJsonObject& anomaly) {
        m_anomalies.prepend(anomaly);
        emit anomaliesChanged();
        emit newAnomalyDetected(anomaly);
    });

    refresh();
}

void HealthController::refresh() {
    auto crashes = m_crashRepo->getRecentCrashes(50);
    m_crashes = QJsonArray();
    for (const auto& c : crashes) {
        m_crashes.append(c.toJson());
    }

    auto anomalies = m_crashRepo->getRecentAnomalies(50);
    m_anomalies = QJsonArray();
    for (const auto& a : anomalies) {
        m_anomalies.append(a.toJson());
    }

    auto summary = m_crashRepo->getCrashSummary(
        QDateTime::currentDateTimeUtc().addDays(-7),
        QDateTime::currentDateTimeUtc());
    m_crashSummary = summary.toJson();

    emit crashesChanged();
    emit anomaliesChanged();
    emit crashSummaryChanged();
}

void HealthController::resolveCrash(const QString& crashId) {
    m_crashRepo->resolveCrash(crashId);
    refresh();
}

QJsonArray HealthController::getCrashesByLayer(const QString& layer) {
    auto crashes = m_crashRepo->getCrashesByLayer(stringToLayerType(layer));
    QJsonArray arr;
    for (const auto& c : crashes) {
        arr.append(c.toJson());
    }
    return arr;
}

QJsonArray HealthController::detectAnomalies(const QString& layer, int hours) {
    return m_anomalyDetector->detectHistoricalAnomalies(layer, hours);
}

} // namespace AutoTV
