#include "trace_repository.h"
#include <QSqlError>
#include <QJsonDocument>
#include "../../core/logging/structured_logger.h"

namespace AutoTV {

TraceRepository::TraceRepository(const QString& connectionName)
    : m_connectionName(connectionName) {}

bool TraceRepository::initialize(const QString& host, int port, const QString& dbName,
                                  const QString& user, const QString& password) {
    m_db = QSqlDatabase::addDatabase("QPSQL", m_connectionName);
    m_db.setHostName(host);
    m_db.setPort(port);
    m_db.setDatabaseName(dbName);
    m_db.setUserName(user);
    m_db.setPassword(password);

    if (!m_db.open()) {
        StructuredLogger::instance().error(
            QString("Failed to connect to PostgreSQL: %1").arg(m_db.lastError().text()));
        return false;
    }

    StructuredLogger::instance().info("Connected to PostgreSQL database",
                                      QJsonObject{{"database", dbName}, {"host", host}});
    return true;
}

bool TraceRepository::saveTrace(const Trace& trace) {
    QSqlQuery query(m_db);
    query.prepare(R"(
        INSERT INTO traces (trace_id, session_id, transaction_name, start_time, end_time,
                           total_latency_ms, overall_status, context)
        VALUES (:trace_id, :session_id, :transaction_name, :start_time, :end_time,
                :total_latency_ms, :overall_status, :context::jsonb)
        ON CONFLICT (trace_id) DO UPDATE SET
            end_time = EXCLUDED.end_time,
            total_latency_ms = EXCLUDED.total_latency_ms,
            overall_status = EXCLUDED.overall_status
    )");

    query.bindValue(":trace_id", trace.traceId);
    query.bindValue(":session_id", trace.sessionId);
    query.bindValue(":transaction_name", trace.transactionName);
    query.bindValue(":start_time", trace.startTime);
    query.bindValue(":end_time", trace.endTime);
    query.bindValue(":total_latency_ms", trace.totalLatencyMs);
    query.bindValue(":overall_status", eventStatusToString(trace.overallStatus));
    query.bindValue(":context", QString(QJsonDocument(trace.context).toJson(QJsonDocument::Compact)));

    if (!query.exec()) {
        StructuredLogger::instance().error(
            QString("Failed to save trace: %1").arg(query.lastError().text()),
            QJsonObject{{"traceId", trace.traceId}});
        return false;
    }

    // Save all spans
    for (const auto& span : trace.spans) {
        if (!saveSpan(span)) {
            return false;
        }
    }

    return true;
}

std::optional<Trace> TraceRepository::getTraceById(const QString& traceId) {
    QSqlQuery query(m_db);
    query.prepare(R"(
        SELECT trace_id, session_id, transaction_name, start_time, end_time,
               total_latency_ms, overall_status, context
        FROM traces WHERE trace_id = :trace_id
    )");
    query.bindValue(":trace_id", traceId);

    if (!query.exec() || !query.next()) {
        return std::nullopt;
    }

    Trace trace;
    trace.traceId = query.value("trace_id").toString();
    trace.sessionId = query.value("session_id").toString();
    trace.transactionName = query.value("transaction_name").toString();
    trace.startTime = query.value("start_time").toDateTime();
    trace.endTime = query.value("end_time").toDateTime();
    trace.totalLatencyMs = query.value("total_latency_ms").toLongLong();
    trace.overallStatus = stringToEventStatus(query.value("overall_status").toString());
    trace.context = QJsonDocument::fromJson(
        query.value("context").toString().toUtf8()).object();

    // Load spans
    trace.spans = getSpansByTraceId(traceId);
    return trace;
}

bool TraceRepository::updateTrace(const Trace& trace) {
    return saveTrace(trace); // UPSERT handles updates
}

bool TraceRepository::deleteTrace(const QString& traceId) {
    QSqlQuery query(m_db);
    query.prepare("DELETE FROM traces WHERE trace_id = :trace_id");
    query.bindValue(":trace_id", traceId);
    return query.exec();
}

bool TraceRepository::saveSpan(const Span& span) {
    QSqlQuery query(m_db);
    query.prepare(R"(
        INSERT INTO spans (span_id, trace_id, parent_span_id, operation_name, layer,
                          status, start_time, end_time, latency_ms, request_payload,
                          response_payload, metadata, events, error_message, retry_count)
        VALUES (:span_id, :trace_id, :parent_span_id, :operation_name, :layer,
                :status, :start_time, :end_time, :latency_ms, :request_payload::jsonb,
                :response_payload::jsonb, :metadata::jsonb, :events::jsonb,
                :error_message, :retry_count)
    )");

    query.bindValue(":span_id", span.spanId);
    query.bindValue(":trace_id", span.traceId);
    query.bindValue(":parent_span_id", span.parentSpanId.isEmpty() ? QVariant() : span.parentSpanId);
    query.bindValue(":operation_name", span.operationName);
    query.bindValue(":layer", layerTypeToString(span.layer));
    query.bindValue(":status", eventStatusToString(span.status));
    query.bindValue(":start_time", span.startTime);
    query.bindValue(":end_time", span.endTime);
    query.bindValue(":latency_ms", span.latencyMs);
    query.bindValue(":request_payload",
        QString(QJsonDocument(span.requestPayload).toJson(QJsonDocument::Compact)));
    query.bindValue(":response_payload",
        QString(QJsonDocument(span.responsePayload).toJson(QJsonDocument::Compact)));
    query.bindValue(":metadata",
        QString(QJsonDocument(span.metadata).toJson(QJsonDocument::Compact)));
    query.bindValue(":events",
        QString(QJsonDocument(span.events).toJson(QJsonDocument::Compact)));
    query.bindValue(":error_message", span.errorMessage);
    query.bindValue(":retry_count", span.retryCount);

    if (!query.exec()) {
        StructuredLogger::instance().error(
            QString("Failed to save span: %1").arg(query.lastError().text()),
            QJsonObject{{"traceId", span.traceId}, {"spanId", span.spanId}});
        return false;
    }
    return true;
}

std::vector<Span> TraceRepository::getSpansByTraceId(const QString& traceId) {
    QSqlQuery query(m_db);
    query.prepare(R"(
        SELECT span_id, trace_id, parent_span_id, operation_name, layer, status,
               start_time, end_time, latency_ms, request_payload, response_payload,
               metadata, events, error_message, retry_count
        FROM spans WHERE trace_id = :trace_id ORDER BY start_time ASC
    )");
    query.bindValue(":trace_id", traceId);

    std::vector<Span> spans;
    if (query.exec()) {
        while (query.next()) {
            spans.push_back(spanFromQuery(query));
        }
    }
    return spans;
}

std::vector<Span> TraceRepository::getSpansByLayer(LayerType layer, int limit) {
    QSqlQuery query(m_db);
    query.prepare(R"(
        SELECT span_id, trace_id, parent_span_id, operation_name, layer, status,
               start_time, end_time, latency_ms, request_payload, response_payload,
               metadata, events, error_message, retry_count
        FROM spans WHERE layer = :layer ORDER BY start_time DESC LIMIT :limit
    )");
    query.bindValue(":layer", layerTypeToString(layer));
    query.bindValue(":limit", limit);

    std::vector<Span> spans;
    if (query.exec()) {
        while (query.next()) {
            spans.push_back(spanFromQuery(query));
        }
    }
    return spans;
}

std::vector<TraceSummary> TraceRepository::getRecentTraces(int limit) {
    QSqlQuery query(m_db);
    query.prepare(R"(
        SELECT trace_id, transaction_name, start_time, total_latency_ms,
               overall_status, span_count, error_count
        FROM v_trace_summary ORDER BY start_time DESC LIMIT :limit
    )");
    query.bindValue(":limit", limit);

    std::vector<TraceSummary> traces;
    if (query.exec()) {
        while (query.next()) {
            traces.push_back(summaryFromQuery(query));
        }
    }
    return traces;
}

std::vector<TraceSummary> TraceRepository::getTracesByStatus(EventStatus status, int limit) {
    QSqlQuery query(m_db);
    query.prepare(R"(
        SELECT trace_id, transaction_name, start_time, total_latency_ms,
               overall_status, span_count, error_count
        FROM v_trace_summary WHERE overall_status = :status
        ORDER BY start_time DESC LIMIT :limit
    )");
    query.bindValue(":status", eventStatusToString(status));
    query.bindValue(":limit", limit);

    std::vector<TraceSummary> traces;
    if (query.exec()) {
        while (query.next()) {
            traces.push_back(summaryFromQuery(query));
        }
    }
    return traces;
}

std::vector<TraceSummary> TraceRepository::getTracesByTimeRange(const QDateTime& start,
                                                                 const QDateTime& end) {
    QSqlQuery query(m_db);
    query.prepare(R"(
        SELECT trace_id, transaction_name, start_time, total_latency_ms,
               overall_status, span_count, error_count
        FROM v_trace_summary WHERE start_time BETWEEN :start AND :end
        ORDER BY start_time DESC
    )");
    query.bindValue(":start", start);
    query.bindValue(":end", end);

    std::vector<TraceSummary> traces;
    if (query.exec()) {
        while (query.next()) {
            traces.push_back(summaryFromQuery(query));
        }
    }
    return traces;
}

std::vector<TraceSummary> TraceRepository::searchTraces(const QString& searchQuery, int limit) {
    QSqlQuery query(m_db);
    query.prepare(R"(
        SELECT trace_id, transaction_name, start_time, total_latency_ms,
               overall_status, span_count, error_count
        FROM v_trace_summary 
        WHERE transaction_name ILIKE :query OR trace_id ILIKE :query
        ORDER BY start_time DESC LIMIT :limit
    )");
    query.bindValue(":query", QString("%%%1%%").arg(searchQuery));
    query.bindValue(":limit", limit);

    std::vector<TraceSummary> traces;
    if (query.exec()) {
        while (query.next()) {
            traces.push_back(summaryFromQuery(query));
        }
    }
    return traces;
}

std::vector<LayerLatency> TraceRepository::getLayerLatencies(int windowHours) {
    QSqlQuery query(m_db);
    query.prepare(R"(
        SELECT layer,
               AVG(latency_ms)::BIGINT as avg_ms,
               PERCENTILE_CONT(0.50) WITHIN GROUP (ORDER BY latency_ms)::BIGINT as p50_ms,
               PERCENTILE_CONT(0.95) WITHIN GROUP (ORDER BY latency_ms)::BIGINT as p95_ms,
               PERCENTILE_CONT(0.99) WITHIN GROUP (ORDER BY latency_ms)::BIGINT as p99_ms,
               MAX(latency_ms) as max_ms,
               COUNT(*) as sample_count
        FROM spans
        WHERE start_time > NOW() - (:hours || ' hours')::INTERVAL
        GROUP BY layer
    )");
    query.bindValue(":hours", windowHours);

    std::vector<LayerLatency> latencies;
    if (query.exec()) {
        while (query.next()) {
            LayerLatency ll;
            ll.layer = stringToLayerType(query.value("layer").toString());
            ll.avgLatencyMs = query.value("avg_ms").toLongLong();
            ll.p50LatencyMs = query.value("p50_ms").toLongLong();
            ll.p95LatencyMs = query.value("p95_ms").toLongLong();
            ll.p99LatencyMs = query.value("p99_ms").toLongLong();
            ll.maxLatencyMs = query.value("max_ms").toLongLong();
            ll.sampleCount = query.value("sample_count").toInt();
            latencies.push_back(ll);
        }
    }
    return latencies;
}

std::vector<qint64> TraceRepository::getLatencyTimeSeries(LayerType layer,
                                                           const QDateTime& start,
                                                           const QDateTime& end) {
    QSqlQuery query(m_db);
    query.prepare(R"(
        SELECT latency_ms FROM spans
        WHERE layer = :layer AND start_time BETWEEN :start AND :end
        ORDER BY start_time ASC
    )");
    query.bindValue(":layer", layerTypeToString(layer));
    query.bindValue(":start", start);
    query.bindValue(":end", end);

    std::vector<qint64> series;
    if (query.exec()) {
        while (query.next()) {
            series.push_back(query.value(0).toLongLong());
        }
    }
    return series;
}

int TraceRepository::getTotalTraceCount() {
    QSqlQuery query(m_db);
    query.exec("SELECT COUNT(*) FROM traces");
    return query.next() ? query.value(0).toInt() : 0;
}

int TraceRepository::getErrorTraceCount(int windowHours) {
    QSqlQuery query(m_db);
    query.prepare(R"(
        SELECT COUNT(*) FROM traces
        WHERE overall_status != 'success'
          AND start_time > NOW() - (:hours || ' hours')::INTERVAL
    )");
    query.bindValue(":hours", windowHours);
    query.exec();
    return query.next() ? query.value(0).toInt() : 0;
}

Span TraceRepository::spanFromQuery(const QSqlQuery& query) const {
    Span span;
    span.spanId = query.value("span_id").toString();
    span.traceId = query.value("trace_id").toString();
    span.parentSpanId = query.value("parent_span_id").toString();
    span.operationName = query.value("operation_name").toString();
    span.layer = stringToLayerType(query.value("layer").toString());
    span.status = stringToEventStatus(query.value("status").toString());
    span.startTime = query.value("start_time").toDateTime();
    span.endTime = query.value("end_time").toDateTime();
    span.latencyMs = query.value("latency_ms").toLongLong();
    span.requestPayload = QJsonDocument::fromJson(
        query.value("request_payload").toString().toUtf8()).object();
    span.responsePayload = QJsonDocument::fromJson(
        query.value("response_payload").toString().toUtf8()).object();
    span.metadata = QJsonDocument::fromJson(
        query.value("metadata").toString().toUtf8()).object();
    span.events = QJsonDocument::fromJson(
        query.value("events").toString().toUtf8()).array();
    span.errorMessage = query.value("error_message").toString();
    span.retryCount = query.value("retry_count").toInt();
    return span;
}

TraceSummary TraceRepository::summaryFromQuery(const QSqlQuery& query) const {
    TraceSummary summary;
    summary.traceId = query.value("trace_id").toString();
    summary.transactionName = query.value("transaction_name").toString();
    summary.timestamp = query.value("start_time").toDateTime();
    summary.totalLatencyMs = query.value("total_latency_ms").toLongLong();
    summary.status = stringToEventStatus(query.value("overall_status").toString());
    summary.spanCount = query.value("span_count").toInt();
    summary.errorCount = query.value("error_count").toInt();
    return summary;
}

} // namespace AutoTV
