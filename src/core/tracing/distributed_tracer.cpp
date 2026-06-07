#include "distributed_tracer.h"
#include <algorithm>

namespace AutoTV {

DistributedTracer::DistributedTracer(QObject* parent)
    : QObject(parent) {}

TraceContext DistributedTracer::startTrace(const QString& transactionName) {
    auto& idGen = TraceIdGenerator::instance();
    QString traceId = idGen.generateTraceId();
    QString sessionId = idGen.generateSessionId();

    TraceContext ctx(traceId);
    ctx.setSessionId(sessionId);

    Trace trace;
    trace.traceId = traceId;
    trace.sessionId = sessionId;
    trace.transactionName = transactionName;
    trace.startTime = QDateTime::currentDateTimeUtc();
    trace.overallStatus = EventStatus::Success;

    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_activeTraces[traceId] = std::move(trace);
    }

    emit traceStarted(traceId, transactionName);
    return ctx;
}

SpanBuilder DistributedTracer::createSpan(const TraceContext& ctx,
                                           const QString& operationName,
                                           LayerType layer) {
    SpanBuilder builder(ctx.traceId(), operationName, layer);
    if (!ctx.parentSpanId().isEmpty()) {
        builder.setParentSpanId(ctx.parentSpanId());
    }
    return builder;
}

void DistributedTracer::recordSpan(const Span& span) {
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        auto it = m_activeTraces.find(span.traceId);
        if (it != m_activeTraces.end()) {
            it->second.spans.push_back(span);
            // Update overall status if this span has an error
            if (span.isError()) {
                it->second.overallStatus = span.status;
            }
        }
    }

    // Notify callbacks
    for (const auto& callback : m_spanCallbacks) {
        callback(span);
    }

    emit spanRecorded(span);
}

Trace DistributedTracer::finishTrace(const QString& traceId) {
    Trace completedTrace;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        auto it = m_activeTraces.find(traceId);
        if (it == m_activeTraces.end()) {
            emit traceError(traceId, "Trace not found");
            return {};
        }

        completedTrace = std::move(it->second);
        m_activeTraces.erase(it);
    }

    completedTrace.endTime = QDateTime::currentDateTimeUtc();
    completedTrace.totalLatencyMs =
        completedTrace.startTime.msecsTo(completedTrace.endTime);

    emit traceCompleted(completedTrace);
    return completedTrace;
}

std::optional<Trace> DistributedTracer::getActiveTrace(const QString& traceId) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_activeTraces.find(traceId);
    if (it != m_activeTraces.end()) {
        return it->second;
    }
    return std::nullopt;
}

void DistributedTracer::registerSpanCallback(SpanCallback callback) {
    m_spanCallbacks.push_back(std::move(callback));
}

} // namespace AutoTV
