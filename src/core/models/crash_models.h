#pragma once

#include <QString>
#include <QDateTime>
#include <QJsonObject>
#include <QJsonArray>
#include <vector>
#include "layer_types.h"

namespace AutoTV {

/**
 * @brief Crash event model for crash analytics
 */
struct CrashEvent {
    QString crashId;
    QString traceId;
    QString spanId;
    LayerType layer;
    QString serviceName;
    QString errorMessage;
    QString stackTrace;
    QString signalType; // SIGSEGV, SIGABRT, etc.
    QJsonObject deviceInfo;
    QJsonObject contextData;
    QDateTime timestamp;
    int occurrenceCount{1};
    bool isResolved{false};

    [[nodiscard]] QJsonObject toJson() const;
    static CrashEvent fromJson(const QJsonObject& json);
};

/**
 * @brief Crash analytics summary
 */
struct CrashSummary {
    int totalCrashes{0};
    int uniqueCrashes{0};
    int resolvedCrashes{0};
    int unresolvedCrashes{0};
    LayerType mostAffectedLayer;
    QString topCrashReason;
    QDateTime periodStart;
    QDateTime periodEnd;
    std::vector<std::pair<LayerType, int>> crashesByLayer;

    [[nodiscard]] QJsonObject toJson() const;
};

/**
 * @brief Anomaly detection result
 */
struct AnomalyEvent {
    QString anomalyId;
    QString traceId;
    LayerType layer;
    QString metricName;
    double expectedValue{0.0};
    double actualValue{0.0};
    double deviationPercent{0.0};
    double confidence{0.0};
    enum class Severity { Low, Medium, High, Critical } severity;
    QDateTime detectedAt;
    QString description;

    [[nodiscard]] QJsonObject toJson() const;
};

} // namespace AutoTV
