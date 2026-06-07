#include "trace_engine.h"
#include "../../core/logging/structured_logger.h"

namespace AutoTV {

TraceEngine::TraceEngine(std::shared_ptr<ITraceRepository> repository, QObject* parent)
    : QObject(parent), m_repository(std::move(repository)) {

    // Connect tracer signals
    connect(&m_tracer, &DistributedTracer::traceCompleted,
            this, [this](const Trace& trace) {
        // Persist completed trace
        m_repository->saveTrace(trace);
        emit traceCompleted(trace.toJson());
    });

    connect(&m_tracer, &DistributedTracer::spanRecorded,
            this, [this](const Span& span) {
        emit spanRecorded(span.toJson());
    });
}

QString TraceEngine::startTransaction(const QString& transactionName) {
    auto ctx = m_tracer.startTrace(transactionName);

    StructuredLogger::instance().info(
        QString("Transaction started: %1").arg(transactionName),
        QJsonObject{{"traceId", ctx.traceId()}, {"transaction", transactionName}});

    return ctx.traceId();
}

bool TraceEngine::recordLayerSpan(const QString& traceId,
                                   const QString& operationName,
                                   const QString& layerName,
                                   const QString& status,
                                   qint64 latencyMs,
                                   const QJsonObject& requestPayload,
                                   const QJsonObject& responsePayload,
                                   const QString& errorMessage) {
    auto activeTrace = m_tracer.getActiveTrace(traceId);
    if (!activeTrace) {
        StructuredLogger::instance().warn(
            QString("Cannot record span - trace not found: %1").arg(traceId));
        return false;
    }

    Span span;
    span.traceId = traceId;
    span.spanId = TraceIdGenerator::instance().generateSpanId();
    span.operationName = operationName;
    span.layer = stringToLayerType(layerName);
    span.status = stringToEventStatus(status);
    span.latencyMs = latencyMs;
    span.startTime = QDateTime::currentDateTimeUtc().addMSecs(-latencyMs);
    span.endTime = QDateTime::currentDateTimeUtc();
    span.requestPayload = requestPayload;
    span.responsePayload = responsePayload;
    span.errorMessage = errorMessage;

    // Set parent span as previous span in trace
    if (!activeTrace->spans.empty()) {
        span.parentSpanId = activeTrace->spans.back().spanId;
    }

    m_tracer.recordSpan(span);

    StructuredLogger::instance().info(
        QString("Span recorded: %1 @ %2").arg(operationName, layerName),
        QJsonObject{{"traceId", traceId}, {"spanId", span.spanId}, {"latencyMs", latencyMs}, {"status", status}});

    return true;
}

bool TraceEngine::completeTransaction(const QString& traceId) {
    auto trace = m_tracer.finishTrace(traceId);
    if (trace.traceId.isEmpty()) {
        return false;
    }

    StructuredLogger::instance().info(
        QString("Transaction completed: %1 (%2ms)")
            .arg(trace.transactionName)
            .arg(trace.totalLatencyMs),
        QJsonObject{{"traceId", traceId}, {"totalLatencyMs", trace.totalLatencyMs},
                    {"status", eventStatusToString(trace.overallStatus)}});

    TraceSummary summary;
    summary.traceId = trace.traceId;
    summary.transactionName = trace.transactionName;
    summary.timestamp = trace.startTime;
    summary.totalLatencyMs = trace.totalLatencyMs;
    summary.status = trace.overallStatus;
    summary.spanCount = static_cast<int>(trace.spans.size());
    summary.errorCount = static_cast<int>(trace.getErrorSpans().size());

    emit newTraceAvailable(summary.toJson());
    return true;
}

QJsonArray TraceEngine::getRecentTraces(int limit) {
    auto traces = m_repository->getRecentTraces(limit);
    QJsonArray arr;
    for (const auto& t : traces) {
        arr.append(t.toJson());
    }
    return arr;
}

QJsonObject TraceEngine::getTraceDetail(const QString& traceId) {
    auto trace = m_repository->getTraceById(traceId);
    return trace ? trace->toJson() : QJsonObject{};
}

QJsonArray TraceEngine::searchTraces(const QString& query) {
    auto traces = m_repository->searchTraces(query);
    QJsonArray arr;
    for (const auto& t : traces) {
        arr.append(t.toJson());
    }
    return arr;
}

QJsonArray TraceEngine::getLayerLatencies() {
    auto latencies = m_repository->getLayerLatencies();
    QJsonArray arr;
    for (const auto& l : latencies) {
        arr.append(l.toJson());
    }
    return arr;
}

} // namespace AutoTV
