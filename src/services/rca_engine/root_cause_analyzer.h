#pragma once

#include <QObject>
#include <QJsonObject>
#include <QJsonArray>
#include <memory>
#include "../../core/models/trace_models.h"
#include "../../repository/interfaces/i_trace_repository.h"

namespace AutoTV {

/**
 * @brief Root Cause Analysis results
 */
struct RootCauseResult {
    QString traceId;
    QString rootCauseSpanId;
    LayerType rootCauseLayer;
    QString rootCauseOperation;
    QString errorMessage;
    double confidence;
    QJsonArray contributingFactors;
    QString recommendation;

    [[nodiscard]] QJsonObject toJson() const {
        QJsonObject obj;
        obj["traceId"] = traceId;
        obj["rootCauseSpanId"] = rootCauseSpanId;
        obj["rootCauseLayer"] = layerTypeToString(rootCauseLayer);
        obj["rootCauseOperation"] = rootCauseOperation;
        obj["errorMessage"] = errorMessage;
        obj["confidence"] = confidence;
        obj["contributingFactors"] = contributingFactors;
        obj["recommendation"] = recommendation;
        return obj;
    }
};

/**
 * @brief Root Cause Analysis engine
 * Analyzes failed traces to identify the most likely root cause
 */
class RootCauseAnalyzer : public QObject {
    Q_OBJECT

public:
    explicit RootCauseAnalyzer(std::shared_ptr<ITraceRepository> repository,
                               QObject* parent = nullptr);

    /**
     * @brief Analyze a specific trace for root cause
     */
    Q_INVOKABLE QJsonObject analyzeTrace(const QString& traceId);

    /**
     * @brief Analyze multiple related traces for patterns
     */
    Q_INVOKABLE QJsonArray analyzePattern(const QStringList& traceIds);

    /**
     * @brief Get top root causes in the system
     */
    Q_INVOKABLE QJsonArray getTopRootCauses(int limit = 10);

signals:
    void rootCauseIdentified(const QJsonObject& result);

private:
    std::shared_ptr<ITraceRepository> m_repository;

    RootCauseResult analyzeTraceInternal(const Trace& trace);
    QString generateRecommendation(const Span& rootCauseSpan);
    double calculateConfidence(const Trace& trace, const Span& suspect);
};

} // namespace AutoTV
