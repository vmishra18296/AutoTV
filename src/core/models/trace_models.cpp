#include "trace_models.h"
#include <QJsonDocument>

namespace AutoTV {

QJsonObject Span::toJson() const {
    QJsonObject obj;
    obj["spanId"] = spanId;
    obj["traceId"] = traceId;
    obj["parentSpanId"] = parentSpanId;
    obj["operationName"] = operationName;
    obj["layer"] = layerTypeToString(layer);
    obj["status"] = eventStatusToString(status);
    obj["startTime"] = startTime.toString(Qt::ISODateWithMs);
    obj["endTime"] = endTime.toString(Qt::ISODateWithMs);
    obj["latencyMs"] = latencyMs;
    obj["requestPayload"] = requestPayload;
    obj["responsePayload"] = responsePayload;
    obj["metadata"] = metadata;
    obj["events"] = events;
    obj["errorMessage"] = errorMessage;
    obj["retryCount"] = retryCount;
    return obj;
}

Span Span::fromJson(const QJsonObject& json) {
    Span span;
    span.spanId = json["spanId"].toString();
    span.traceId = json["traceId"].toString();
    span.parentSpanId = json["parentSpanId"].toString();
    span.operationName = json["operationName"].toString();
    span.layer = stringToLayerType(json["layer"].toString());
    span.status = stringToEventStatus(json["status"].toString());
    span.startTime = QDateTime::fromString(json["startTime"].toString(), Qt::ISODateWithMs);
    span.endTime = QDateTime::fromString(json["endTime"].toString(), Qt::ISODateWithMs);
    span.latencyMs = json["latencyMs"].toInteger();
    span.requestPayload = json["requestPayload"].toObject();
    span.responsePayload = json["responsePayload"].toObject();
    span.metadata = json["metadata"].toObject();
    span.events = json["events"].toArray();
    span.errorMessage = json["errorMessage"].toString();
    span.retryCount = json["retryCount"].toInt();
    return span;
}

QJsonObject Trace::toJson() const {
    QJsonObject obj;
    obj["traceId"] = traceId;
    obj["sessionId"] = sessionId;
    obj["transactionName"] = transactionName;
    obj["startTime"] = startTime.toString(Qt::ISODateWithMs);
    obj["endTime"] = endTime.toString(Qt::ISODateWithMs);
    obj["totalLatencyMs"] = totalLatencyMs;
    obj["overallStatus"] = eventStatusToString(overallStatus);
    obj["context"] = context;

    QJsonArray spanArray;
    for (const auto& span : spans) {
        spanArray.append(span.toJson());
    }
    obj["spans"] = spanArray;
    return obj;
}

Trace Trace::fromJson(const QJsonObject& json) {
    Trace trace;
    trace.traceId = json["traceId"].toString();
    trace.sessionId = json["sessionId"].toString();
    trace.transactionName = json["transactionName"].toString();
    trace.startTime = QDateTime::fromString(json["startTime"].toString(), Qt::ISODateWithMs);
    trace.endTime = QDateTime::fromString(json["endTime"].toString(), Qt::ISODateWithMs);
    trace.totalLatencyMs = json["totalLatencyMs"].toInteger();
    trace.overallStatus = stringToEventStatus(json["overallStatus"].toString());
    trace.context = json["context"].toObject();

    const auto spanArray = json["spans"].toArray();
    for (const auto& spanVal : spanArray) {
        trace.spans.push_back(Span::fromJson(spanVal.toObject()));
    }
    return trace;
}

std::optional<Span> Trace::findSpanByLayer(LayerType layer) const {
    for (const auto& span : spans) {
        if (span.layer == layer) {
            return span;
        }
    }
    return std::nullopt;
}

std::vector<Span> Trace::getErrorSpans() const {
    std::vector<Span> errors;
    for (const auto& span : spans) {
        if (span.isError()) {
            errors.push_back(span);
        }
    }
    return errors;
}

bool Trace::hasErrors() const {
    return overallStatus != EventStatus::Success;
}

QJsonObject TraceSummary::toJson() const {
    QJsonObject obj;
    obj["traceId"] = traceId;
    obj["transactionName"] = transactionName;
    obj["timestamp"] = timestamp.toString(Qt::ISODateWithMs);
    obj["totalLatencyMs"] = totalLatencyMs;
    obj["status"] = eventStatusToString(status);
    obj["spanCount"] = spanCount;
    obj["errorCount"] = errorCount;
    obj["rootCause"] = rootCause;
    return obj;
}

QJsonObject LayerLatency::toJson() const {
    QJsonObject obj;
    obj["layer"] = layerTypeToString(layer);
    obj["avgLatencyMs"] = avgLatencyMs;
    obj["p50LatencyMs"] = p50LatencyMs;
    obj["p95LatencyMs"] = p95LatencyMs;
    obj["p99LatencyMs"] = p99LatencyMs;
    obj["maxLatencyMs"] = maxLatencyMs;
    obj["sampleCount"] = sampleCount;
    return obj;
}

} // namespace AutoTV
