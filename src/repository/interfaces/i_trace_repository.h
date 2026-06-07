#pragma once

#include <QString>
#include <QDateTime>
#include <vector>
#include <optional>
#include <functional>
#include "../../core/models/trace_models.h"

namespace AutoTV {

/**
 * @brief Repository interface for trace persistence operations
 * Follows the Repository Pattern for clean separation of concerns
 */
class ITraceRepository {
public:
    virtual ~ITraceRepository() = default;

    // CRUD operations
    virtual bool saveTrace(const Trace& trace) = 0;
    virtual std::optional<Trace> getTraceById(const QString& traceId) = 0;
    virtual bool updateTrace(const Trace& trace) = 0;
    virtual bool deleteTrace(const QString& traceId) = 0;

    // Span operations
    virtual bool saveSpan(const Span& span) = 0;
    virtual std::vector<Span> getSpansByTraceId(const QString& traceId) = 0;
    virtual std::vector<Span> getSpansByLayer(LayerType layer, int limit = 100) = 0;

    // Query operations
    virtual std::vector<TraceSummary> getRecentTraces(int limit = 50) = 0;
    virtual std::vector<TraceSummary> getTracesByStatus(EventStatus status, int limit = 50) = 0;
    virtual std::vector<TraceSummary> getTracesByTimeRange(const QDateTime& start,
                                                           const QDateTime& end) = 0;
    virtual std::vector<TraceSummary> searchTraces(const QString& query, int limit = 50) = 0;

    // Latency analytics
    virtual std::vector<LayerLatency> getLayerLatencies(int windowHours = 1) = 0;
    virtual std::vector<qint64> getLatencyTimeSeries(LayerType layer,
                                                      const QDateTime& start,
                                                      const QDateTime& end) = 0;

    // Statistics
    virtual int getTotalTraceCount() = 0;
    virtual int getErrorTraceCount(int windowHours = 1) = 0;
};

} // namespace AutoTV
