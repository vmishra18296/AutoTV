#include "crash_models.h"

namespace AutoTV {

QJsonObject CrashEvent::toJson() const {
    QJsonObject obj;
    obj["crashId"] = crashId;
    obj["traceId"] = traceId;
    obj["spanId"] = spanId;
    obj["layer"] = layerTypeToString(layer);
    obj["serviceName"] = serviceName;
    obj["errorMessage"] = errorMessage;
    obj["stackTrace"] = stackTrace;
    obj["signalType"] = signalType;
    obj["deviceInfo"] = deviceInfo;
    obj["contextData"] = contextData;
    obj["timestamp"] = timestamp.toString(Qt::ISODateWithMs);
    obj["occurrenceCount"] = occurrenceCount;
    obj["isResolved"] = isResolved;
    return obj;
}

CrashEvent CrashEvent::fromJson(const QJsonObject& json) {
    CrashEvent crash;
    crash.crashId = json["crashId"].toString();
    crash.traceId = json["traceId"].toString();
    crash.spanId = json["spanId"].toString();
    crash.layer = stringToLayerType(json["layer"].toString());
    crash.serviceName = json["serviceName"].toString();
    crash.errorMessage = json["errorMessage"].toString();
    crash.stackTrace = json["stackTrace"].toString();
    crash.signalType = json["signalType"].toString();
    crash.deviceInfo = json["deviceInfo"].toObject();
    crash.contextData = json["contextData"].toObject();
    crash.timestamp = QDateTime::fromString(json["timestamp"].toString(), Qt::ISODateWithMs);
    crash.occurrenceCount = json["occurrenceCount"].toInt();
    crash.isResolved = json["isResolved"].toBool();
    return crash;
}

QJsonObject CrashSummary::toJson() const {
    QJsonObject obj;
    obj["totalCrashes"] = totalCrashes;
    obj["uniqueCrashes"] = uniqueCrashes;
    obj["resolvedCrashes"] = resolvedCrashes;
    obj["unresolvedCrashes"] = unresolvedCrashes;
    obj["mostAffectedLayer"] = layerTypeToString(mostAffectedLayer);
    obj["topCrashReason"] = topCrashReason;
    obj["periodStart"] = periodStart.toString(Qt::ISODateWithMs);
    obj["periodEnd"] = periodEnd.toString(Qt::ISODateWithMs);

    QJsonArray layerArray;
    for (const auto& [layer, count] : crashesByLayer) {
        QJsonObject entry;
        entry["layer"] = layerTypeToString(layer);
        entry["count"] = count;
        layerArray.append(entry);
    }
    obj["crashesByLayer"] = layerArray;
    return obj;
}

QJsonObject AnomalyEvent::toJson() const {
    QJsonObject obj;
    obj["anomalyId"] = anomalyId;
    obj["traceId"] = traceId;
    obj["layer"] = layerTypeToString(layer);
    obj["metricName"] = metricName;
    obj["expectedValue"] = expectedValue;
    obj["actualValue"] = actualValue;
    obj["deviationPercent"] = deviationPercent;
    obj["confidence"] = confidence;
    QString sevStr;
    switch (severity) {
        case Severity::Low: sevStr = "low"; break;
        case Severity::Medium: sevStr = "medium"; break;
        case Severity::High: sevStr = "high"; break;
        case Severity::Critical: sevStr = "critical"; break;
    }
    obj["severity"] = sevStr;
    obj["detectedAt"] = detectedAt.toString(Qt::ISODateWithMs);
    obj["description"] = description;
    return obj;
}

} // namespace AutoTV
