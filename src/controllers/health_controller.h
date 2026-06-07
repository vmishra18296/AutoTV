#pragma once
#include <QObject>
#include <QQmlEngine>
#include <QJsonObject>
#include <QJsonArray>
#include "../services/anomaly_engine/anomaly_detector.h"
#include "../repository/interfaces/i_crash_repository.h"

namespace AutoTV {

class HealthController : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Created in C++")
    Q_PROPERTY(QJsonArray crashes READ crashes NOTIFY crashesChanged)
    Q_PROPERTY(QJsonArray anomalies READ anomalies NOTIFY anomaliesChanged)
    Q_PROPERTY(QJsonObject crashSummary READ crashSummary NOTIFY crashSummaryChanged)

public:
    explicit HealthController(std::shared_ptr<ICrashRepository> crashRepo,
                              AnomalyDetector* anomalyDetector,
                              QObject* parent = nullptr);

    [[nodiscard]] QJsonArray crashes() const { return m_crashes; }
    [[nodiscard]] QJsonArray anomalies() const { return m_anomalies; }
    [[nodiscard]] QJsonObject crashSummary() const { return m_crashSummary; }

    Q_INVOKABLE void refresh();
    Q_INVOKABLE void resolveCrash(const QString& crashId);
    Q_INVOKABLE QJsonArray getCrashesByLayer(const QString& layer);
    Q_INVOKABLE QJsonArray detectAnomalies(const QString& layer, int hours = 1);

signals:
    void crashesChanged();
    void anomaliesChanged();
    void crashSummaryChanged();
    void newAnomalyDetected(const QJsonObject& anomaly);

private:
    std::shared_ptr<ICrashRepository> m_crashRepo;
    AnomalyDetector* m_anomalyDetector;
    QJsonArray m_crashes;
    QJsonArray m_anomalies;
    QJsonObject m_crashSummary;
};

} // namespace AutoTV
