#pragma once

#include <QObject>
#include <QString>
#include <QJsonObject>
#include <memory>
#include <functional>
#include <mutex>
#include <vector>

#include "../models/trace_models.h"
#include "../models/layer_types.h"
#include "trace_context.h"
#include "span.h"
#include "trace_id_generator.h"

namespace AutoTV {

/**
 * @brief Central distributed tracer that manages trace lifecycle
 * Coordinates span creation, context propagation, and trace completion
 */
class DistributedTracer : public QObject {
    Q_OBJECT

public:
    explicit DistributedTracer(QObject* parent = nullptr);
    ~DistributedTracer() override = default;

    /**
     * @brief Start a new trace transaction
     * @param transactionName Descriptive name of the transaction
     * @return TraceContext for propagation
     */
    TraceContext startTrace(const QString& transactionName);

    /**
     * @brief Create a new span within a trace
     */
    SpanBuilder createSpan(const TraceContext& ctx, const QString& operationName, LayerType layer);

    /**
     * @brief Record a completed span
     */
    void recordSpan(const Span& span);

    /**
     * @brief Finish a trace and emit the complete trace
     */
    Trace finishTrace(const QString& traceId);

    /**
     * @brief Get active trace by ID
     */
    [[nodiscard]] std::optional<Trace> getActiveTrace(const QString& traceId) const;

    /**
     * @brief Register a callback for span completion events
     */
    using SpanCallback = std::function<void(const Span&)>;
    void registerSpanCallback(SpanCallback callback);

signals:
    void traceStarted(const QString& traceId, const QString& transactionName);
    void spanRecorded(const Span& span);
    void traceCompleted(const Trace& trace);
    void traceError(const QString& traceId, const QString& error);

private:
    mutable std::mutex m_mutex;
    std::unordered_map<QString, Trace> m_activeTraces;
    std::vector<SpanCallback> m_spanCallbacks;
};

} // namespace AutoTV
