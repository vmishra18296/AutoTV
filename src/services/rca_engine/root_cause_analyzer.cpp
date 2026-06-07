#include "root_cause_analyzer.h"
#include "../../core/logging/structured_logger.h"
#include <algorithm>

namespace AutoTV {

RootCauseAnalyzer::RootCauseAnalyzer(std::shared_ptr<ITraceRepository> repository,
                                     QObject* parent)
    : QObject(parent), m_repository(std::move(repository)) {}

QJsonObject RootCauseAnalyzer::analyzeTrace(const QString& traceId) {
    auto trace = m_repository->getTraceById(traceId);
    if (!trace) {
        return QJsonObject{{"error", "Trace not found"}};
    }

    auto result = analyzeTraceInternal(*trace);
    emit rootCauseIdentified(result.toJson());
    return result.toJson();
}

QJsonArray RootCauseAnalyzer::analyzePattern(const QStringList& traceIds) {
    QJsonArray results;
    std::map<QString, int> layerFailureCounts;

    for (const auto& traceId : traceIds) {
        auto trace = m_repository->getTraceById(traceId);
        if (trace && trace->hasErrors()) {
            auto result = analyzeTraceInternal(*trace);
            layerFailureCounts[layerTypeToString(result.rootCauseLayer)]++;
            results.append(result.toJson());
        }
    }

    // Add pattern summary
    QJsonObject patternSummary;
    patternSummary["analyzedTraces"] = static_cast<int>(traceIds.size());

    QJsonArray layerBreakdown;
    for (const auto& [layer, count] : layerFailureCounts) {
        QJsonObject entry;
        entry["layer"] = layer;
        entry["failureCount"] = count;
        entry["percentage"] = (static_cast<double>(count) / traceIds.size()) * 100.0;
        layerBreakdown.append(entry);
    }
    patternSummary["layerBreakdown"] = layerBreakdown;
    results.append(patternSummary);

    return results;
}

QJsonArray RootCauseAnalyzer::getTopRootCauses(int limit) {
    // Get recent failed traces and analyze them
    auto failedTraces = m_repository->getTracesByStatus(EventStatus::Failure, limit);
    std::map<QString, int> rootCauseCounts;

    for (const auto& summary : failedTraces) {
        auto trace = m_repository->getTraceById(summary.traceId);
        if (trace) {
            auto result = analyzeTraceInternal(*trace);
            QString key = QString("%1::%2")
                .arg(layerTypeToString(result.rootCauseLayer), result.errorMessage);
            rootCauseCounts[key]++;
        }
    }

    // Sort by frequency
    std::vector<std::pair<QString, int>> sorted(rootCauseCounts.begin(), rootCauseCounts.end());
    std::sort(sorted.begin(), sorted.end(),
              [](const auto& a, const auto& b) { return a.second > b.second; });

    QJsonArray results;
    int count = 0;
    for (const auto& [cause, freq] : sorted) {
        if (count >= limit) break;
        auto parts = cause.split("::");
        QJsonObject entry;
        entry["layer"] = parts.value(0);
        entry["error"] = parts.value(1);
        entry["frequency"] = freq;
        results.append(entry);
        count++;
    }
    return results;
}

RootCauseResult RootCauseAnalyzer::analyzeTraceInternal(const Trace& trace) {
    RootCauseResult result;
    result.traceId = trace.traceId;

    auto errorSpans = trace.getErrorSpans();
    if (errorSpans.empty()) {
        result.confidence = 0.0;
        result.recommendation = "No errors found in trace";
        return result;
    }

    // Strategy: Find the earliest error span that doesn't have a failed parent
    // This is likely the root cause - the first point of failure
    const Span* rootCause = nullptr;
    for (const auto& span : errorSpans) {
        bool parentFailed = false;
        for (const auto& other : errorSpans) {
            if (other.spanId == span.parentSpanId) {
                parentFailed = true;
                break;
            }
        }
        if (!parentFailed) {
            rootCause = &span;
            break;
        }
    }

    if (!rootCause) {
        rootCause = &errorSpans.front();
    }

    result.rootCauseSpanId = rootCause->spanId;
    result.rootCauseLayer = rootCause->layer;
    result.rootCauseOperation = rootCause->operationName;
    result.errorMessage = rootCause->errorMessage;
    result.confidence = calculateConfidence(trace, *rootCause);
    result.recommendation = generateRecommendation(*rootCause);

    // Contributing factors
    QJsonArray factors;
    for (const auto& span : trace.spans) {
        if (span.latencyMs > 1000) { // High latency spans
            QJsonObject factor;
            factor["type"] = "high_latency";
            factor["layer"] = layerTypeToString(span.layer);
            factor["latencyMs"] = span.latencyMs;
            factors.append(factor);
        }
        if (span.retryCount > 0) {
            QJsonObject factor;
            factor["type"] = "retries";
            factor["layer"] = layerTypeToString(span.layer);
            factor["retryCount"] = span.retryCount;
            factors.append(factor);
        }
    }
    result.contributingFactors = factors;

    return result;
}

QString RootCauseAnalyzer::generateRecommendation(const Span& rootCauseSpan) {
    switch (rootCauseSpan.status) {
        case EventStatus::Timeout:
            return QString("Timeout at %1 layer. Check network connectivity, "
                          "increase timeout threshold, or investigate %2 performance.")
                .arg(layerTypeToString(rootCauseSpan.layer), rootCauseSpan.operationName);

        case EventStatus::Crash:
            return QString("Crash detected at %1 layer (%2). "
                          "Review stack trace, check memory allocation, "
                          "and verify signal handling.")
                .arg(layerTypeToString(rootCauseSpan.layer), rootCauseSpan.errorMessage);

        case EventStatus::Failure:
            return QString("Failure at %1 layer: %2. "
                          "Verify service availability and request format.")
                .arg(layerTypeToString(rootCauseSpan.layer), rootCauseSpan.errorMessage);

        default:
            return "Review trace timeline for anomalies.";
    }
}

double RootCauseAnalyzer::calculateConfidence(const Trace& trace, const Span& suspect) {
    double confidence = 0.5; // Base confidence

    // Higher confidence if it's the first error
    auto errorSpans = trace.getErrorSpans();
    if (!errorSpans.empty() && errorSpans.front().spanId == suspect.spanId) {
        confidence += 0.2;
    }

    // Higher confidence if it has a crash status
    if (suspect.status == EventStatus::Crash) {
        confidence += 0.15;
    }

    // Higher confidence if downstream spans also failed
    int downstreamFailures = 0;
    bool foundSuspect = false;
    for (const auto& span : trace.spans) {
        if (span.spanId == suspect.spanId) {
            foundSuspect = true;
            continue;
        }
        if (foundSuspect && span.isError()) {
            downstreamFailures++;
        }
    }
    if (downstreamFailures > 0) {
        confidence += 0.1;
    }

    return std::min(confidence, 0.99);
}

} // namespace AutoTV
