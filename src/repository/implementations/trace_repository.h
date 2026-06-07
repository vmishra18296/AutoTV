#pragma once

#include "../interfaces/i_trace_repository.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <memory>

namespace AutoTV {

/**
 * @brief PostgreSQL implementation of ITraceRepository
 */
class TraceRepository : public ITraceRepository {
public:
    explicit TraceRepository(const QString& connectionName = "autotv_main");
    ~TraceRepository() override = default;

    bool initialize(const QString& host, int port, const QString& dbName,
                   const QString& user, const QString& password);

    // ITraceRepository interface
    bool saveTrace(const Trace& trace) override;
    std::optional<Trace> getTraceById(const QString& traceId) override;
    bool updateTrace(const Trace& trace) override;
    bool deleteTrace(const QString& traceId) override;

    bool saveSpan(const Span& span) override;
    std::vector<Span> getSpansByTraceId(const QString& traceId) override;
    std::vector<Span> getSpansByLayer(LayerType layer, int limit = 100) override;

    std::vector<TraceSummary> getRecentTraces(int limit = 50) override;
    std::vector<TraceSummary> getTracesByStatus(EventStatus status, int limit = 50) override;
    std::vector<TraceSummary> getTracesByTimeRange(const QDateTime& start,
                                                    const QDateTime& end) override;
    std::vector<TraceSummary> searchTraces(const QString& query, int limit = 50) override;

    std::vector<LayerLatency> getLayerLatencies(int windowHours = 1) override;
    std::vector<qint64> getLatencyTimeSeries(LayerType layer,
                                              const QDateTime& start,
                                              const QDateTime& end) override;

    int getTotalTraceCount() override;
    int getErrorTraceCount(int windowHours = 1) override;

private:
    QString m_connectionName;
    QSqlDatabase m_db;

    Span spanFromQuery(const QSqlQuery& query) const;
    TraceSummary summaryFromQuery(const QSqlQuery& query) const;
};

} // namespace AutoTV
