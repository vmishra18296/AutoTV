#include "anomaly_detector.h"
#include "../../core/utils/uuid_generator.h"
#include "../../core/logging/structured_logger.h"
#include <algorithm>
#include <numeric>
#include <cmath>

namespace AutoTV {

AnomalyDetector::AnomalyDetector(std::shared_ptr<ITraceRepository> traceRepo,
                                 std::shared_ptr<ICrashRepository> crashRepo,
                                 QObject* parent)
    : QObject(parent), m_traceRepo(std::move(traceRepo)), m_crashRepo(std::move(crashRepo)) {}

void AnomalyDetector::processSpan(const QJsonObject& spanData) {
    Span span = Span::fromJson(spanData);
    updateStats(span.layer, span.latencyMs);

    if (isAnomaly(span.layer, span.latencyMs)) {
        auto& stats = m_layerStats[span.layer];
        double deviation = (stats.stddev > 0)
            ? ((span.latencyMs - stats.mean) / stats.stddev)
            : 0.0;

        AnomalyEvent anomaly = createAnomalyEvent(span, deviation);
        m_crashRepo->saveAnomalyEvent(anomaly);

        StructuredLogger::instance().warn(
            QString("Anomaly detected: %1 latency spike (%2ms, z-score: %3)")
                .arg(layerTypeToString(span.layer))
                .arg(span.latencyMs)
                .arg(deviation, 0, 'f', 2),
            QJsonObject{{"traceId", span.traceId}, {"spanId", span.spanId}});

        emit anomalyDetected(anomaly.toJson());
    }
}

QJsonArray AnomalyDetector::getActiveAnomalies() {
    auto anomalies = m_crashRepo->getRecentAnomalies(50);
    QJsonArray arr;
    for (const auto& a : anomalies) {
        arr.append(a.toJson());
    }
    return arr;
}

QJsonArray AnomalyDetector::detectHistoricalAnomalies(const QString& layerName, int hours) {
    LayerType layer = stringToLayerType(layerName);
    QDateTime end = QDateTime::currentDateTimeUtc();
    QDateTime start = end.addSecs(-hours * 3600);

    auto latencies = m_traceRepo->getLatencyTimeSeries(layer, start, end);

    if (latencies.size() < 10) {
        return QJsonArray{};
    }

    // Calculate baseline statistics
    double sum = std::accumulate(latencies.begin(), latencies.end(), 0.0);
    double mean = sum / latencies.size();

    double sqSum = 0.0;
    for (auto val : latencies) {
        sqSum += (val - mean) * (val - mean);
    }
    double stddev = std::sqrt(sqSum / latencies.size());

    QJsonArray anomalies;
    for (size_t i = 0; i < latencies.size(); ++i) {
        double zScore = (stddev > 0) ? ((latencies[i] - mean) / stddev) : 0.0;
        if (std::abs(zScore) > m_zScoreThreshold) {
            QJsonObject entry;
            entry["index"] = static_cast<int>(i);
            entry["latencyMs"] = latencies[i];
            entry["zScore"] = zScore;
            entry["deviation"] = ((latencies[i] - mean) / mean) * 100.0;
            anomalies.append(entry);
        }
    }
    return anomalies;
}

void AnomalyDetector::updateStats(LayerType layer, qint64 latencyMs) {
    auto& stats = m_layerStats[layer];
    stats.latencyWindow.push_back(latencyMs);

    if (static_cast<int>(stats.latencyWindow.size()) > m_windowSize) {
        stats.latencyWindow.pop_front();
    }

    // Recalculate statistics
    if (stats.latencyWindow.size() >= 10) {
        double sum = std::accumulate(stats.latencyWindow.begin(),
                                     stats.latencyWindow.end(), 0.0);
        stats.mean = sum / stats.latencyWindow.size();

        double sqSum = 0.0;
        for (auto val : stats.latencyWindow) {
            sqSum += (val - stats.mean) * (val - stats.mean);
        }
        stats.stddev = std::sqrt(sqSum / stats.latencyWindow.size());

        // Calculate IQR
        std::vector<qint64> sorted(stats.latencyWindow.begin(), stats.latencyWindow.end());
        std::sort(sorted.begin(), sorted.end());
        stats.p25 = sorted[sorted.size() / 4];
        stats.p75 = sorted[sorted.size() * 3 / 4];
    }
}

bool AnomalyDetector::isAnomaly(LayerType layer, qint64 latencyMs) {
    auto& stats = m_layerStats[layer];
    if (stats.latencyWindow.size() < 10 || stats.stddev == 0.0) {
        return false;
    }

    // Z-score method
    double zScore = (latencyMs - stats.mean) / stats.stddev;
    if (std::abs(zScore) > m_zScoreThreshold) {
        return true;
    }

    // IQR method (for non-normal distributions)
    qint64 iqr = stats.p75 - stats.p25;
    qint64 upperFence = stats.p75 + static_cast<qint64>(1.5 * iqr);
    if (latencyMs > upperFence) {
        return true;
    }

    return false;
}

AnomalyEvent AnomalyDetector::createAnomalyEvent(const Span& span, double deviation) {
    AnomalyEvent event;
    event.anomalyId = UuidGenerator::generate();
    event.traceId = span.traceId;
    event.layer = span.layer;
    event.metricName = "latency_ms";
    event.expectedValue = m_layerStats[span.layer].mean;
    event.actualValue = static_cast<double>(span.latencyMs);
    event.deviationPercent = ((span.latencyMs - event.expectedValue) / event.expectedValue) * 100.0;
    event.confidence = std::min(0.99, 0.5 + (std::abs(deviation) - m_zScoreThreshold) * 0.1);
    event.detectedAt = QDateTime::currentDateTimeUtc();

    if (std::abs(deviation) > 5.0) {
        event.severity = AnomalyEvent::Severity::Critical;
    } else if (std::abs(deviation) > 4.0) {
        event.severity = AnomalyEvent::Severity::High;
    } else if (std::abs(deviation) > 3.5) {
        event.severity = AnomalyEvent::Severity::Medium;
    } else {
        event.severity = AnomalyEvent::Severity::Low;
    }

    event.description = QString("Latency spike detected at %1: %2ms (expected ~%3ms, z-score: %4)")
        .arg(layerTypeToString(span.layer))
        .arg(span.latencyMs)
        .arg(static_cast<qint64>(event.expectedValue))
        .arg(deviation, 0, 'f', 2);

    return event;
}

} // namespace AutoTV
