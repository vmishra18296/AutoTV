#pragma once

#include <QObject>
#include <QJsonObject>
#include <QJsonArray>
#include <deque>
#include <map>
#include <memory>
#include "../../core/models/trace_models.h"
#include "../../core/models/crash_models.h"
#include "../../repository/interfaces/i_crash_repository.h"
#include "../../repository/interfaces/i_trace_repository.h"

namespace AutoTV {

/**
 * @brief Anomaly detection engine using statistical methods
 * Detects latency spikes and unusual patterns using Z-score and IQR methods
 */
class AnomalyDetector : public QObject {
    Q_OBJECT

public:
    explicit AnomalyDetector(std::shared_ptr<ITraceRepository> traceRepo,
                             std::shared_ptr<ICrashRepository> crashRepo,
                             QObject* parent = nullptr);

    /**
     * @brief Process a new span and check for anomalies
     */
    Q_INVOKABLE void processSpan(const QJsonObject& spanData);

    /**
     * @brief Get current anomaly alerts
     */
    Q_INVOKABLE QJsonArray getActiveAnomalies();

    /**
     * @brief Configure detection thresholds
     */
    Q_INVOKABLE void setZScoreThreshold(double threshold) { m_zScoreThreshold = threshold; }
    Q_INVOKABLE void setWindowSize(int size) { m_windowSize = size; }

    /**
     * @brief Run batch anomaly detection on historical data
     */
    Q_INVOKABLE QJsonArray detectHistoricalAnomalies(const QString& layerName, int hours = 1);

signals:
    void anomalyDetected(const QJsonObject& anomaly);

private:
    struct LayerStats {
        std::deque<qint64> latencyWindow;
        double mean{0.0};
        double stddev{0.0};
        qint64 p75{0};
        qint64 p25{0};
    };

    std::shared_ptr<ITraceRepository> m_traceRepo;
    std::shared_ptr<ICrashRepository> m_crashRepo;
    std::map<LayerType, LayerStats> m_layerStats;

    double m_zScoreThreshold{3.0};
    int m_windowSize{100};

    void updateStats(LayerType layer, qint64 latencyMs);
    bool isAnomaly(LayerType layer, qint64 latencyMs);
    AnomalyEvent createAnomalyEvent(const Span& span, double deviation);
};

} // namespace AutoTV
