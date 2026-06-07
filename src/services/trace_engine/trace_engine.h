#pragma once

#include <QObject>
#include <memory>
#include "../../core/tracing/distributed_tracer.h"
#include "../../repository/interfaces/i_trace_repository.h"
#include "../../core/models/trace_models.h"

namespace AutoTV {

/**
 * @brief Main trace processing engine
 * Orchestrates trace lifecycle, persistence, and real-time streaming
 */
class TraceEngine : public QObject {
    Q_OBJECT

public:
    explicit TraceEngine(std::shared_ptr<ITraceRepository> repository,
                         QObject* parent = nullptr);
    ~TraceEngine() override = default;

    /**
     * @brief Start a new end-to-end trace transaction
     */
    Q_INVOKABLE QString startTransaction(const QString& transactionName);

    /**
     * @brief Record a span event for a given trace
     */
    Q_INVOKABLE bool recordLayerSpan(const QString& traceId,
                                      const QString& operationName,
                                      const QString& layerName,
                                      const QString& status,
                                      qint64 latencyMs,
                                      const QJsonObject& requestPayload = {},
                                      const QJsonObject& responsePayload = {},
                                      const QString& errorMessage = {});

    /**
     * @brief Complete a trace transaction
     */
    Q_INVOKABLE bool completeTransaction(const QString& traceId);

    /**
     * @brief Get recent trace summaries for dashboard
     */
    Q_INVOKABLE QJsonArray getRecentTraces(int limit = 50);

    /**
     * @brief Get full trace detail by ID
     */
    Q_INVOKABLE QJsonObject getTraceDetail(const QString& traceId);

    /**
     * @brief Search traces
     */
    Q_INVOKABLE QJsonArray searchTraces(const QString& query);

    /**
     * @brief Get layer latency statistics
     */
    Q_INVOKABLE QJsonArray getLayerLatencies();

    DistributedTracer* tracer() { return &m_tracer; }

signals:
    void newTraceAvailable(const QJsonObject& traceSummary);
    void spanRecorded(const QJsonObject& spanData);
    void traceCompleted(const QJsonObject& traceData);

private:
    DistributedTracer m_tracer;
    std::shared_ptr<ITraceRepository> m_repository;
};

} // namespace AutoTV
