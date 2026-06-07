#include "crash_repository.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QJsonDocument>

namespace AutoTV {

CrashRepository::CrashRepository(const QString& connectionName)
    : m_connectionName(connectionName) {}

bool CrashRepository::saveCrashEvent(const CrashEvent& crash) {
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery query(db);
    query.prepare(R"(
        INSERT INTO crash_events (crash_id, trace_id, span_id, layer, service_name,
            error_message, stack_trace, signal_type, device_info, context_data,
            occurrence_count, is_resolved)
        VALUES (:crash_id, :trace_id, :span_id, :layer, :service_name,
            :error_message, :stack_trace, :signal_type, :device_info::jsonb,
            :context_data::jsonb, :occurrence_count, :is_resolved)
        ON CONFLICT (crash_id) DO UPDATE SET
            occurrence_count = crash_events.occurrence_count + 1,
            last_seen = NOW()
    )");

    query.bindValue(":crash_id", crash.crashId);
    query.bindValue(":trace_id", crash.traceId);
    query.bindValue(":span_id", crash.spanId);
    query.bindValue(":layer", layerTypeToString(crash.layer));
    query.bindValue(":service_name", crash.serviceName);
    query.bindValue(":error_message", crash.errorMessage);
    query.bindValue(":stack_trace", crash.stackTrace);
    query.bindValue(":signal_type", crash.signalType);
    query.bindValue(":device_info", QString(QJsonDocument(crash.deviceInfo).toJson(QJsonDocument::Compact)));
    query.bindValue(":context_data", QString(QJsonDocument(crash.contextData).toJson(QJsonDocument::Compact)));
    query.bindValue(":occurrence_count", crash.occurrenceCount);
    query.bindValue(":is_resolved", crash.isResolved);

    return query.exec();
}

std::optional<CrashEvent> CrashRepository::getCrashById(const QString& crashId) {
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery query(db);
    query.prepare("SELECT * FROM crash_events WHERE crash_id = :id");
    query.bindValue(":id", crashId);

    if (query.exec() && query.next()) {
        CrashEvent c;
        c.crashId = query.value("crash_id").toString();
        c.traceId = query.value("trace_id").toString();
        c.spanId = query.value("span_id").toString();
        c.layer = stringToLayerType(query.value("layer").toString());
        c.serviceName = query.value("service_name").toString();
        c.errorMessage = query.value("error_message").toString();
        c.stackTrace = query.value("stack_trace").toString();
        c.signalType = query.value("signal_type").toString();
        c.occurrenceCount = query.value("occurrence_count").toInt();
        c.isResolved = query.value("is_resolved").toBool();
        c.timestamp = query.value("first_seen").toDateTime();
        return c;
    }
    return std::nullopt;
}

std::vector<CrashEvent> CrashRepository::getRecentCrashes(int limit) {
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery query(db);
    query.prepare("SELECT * FROM crash_events ORDER BY last_seen DESC LIMIT :limit");
    query.bindValue(":limit", limit);

    std::vector<CrashEvent> crashes;
    if (query.exec()) {
        while (query.next()) {
            CrashEvent c;
            c.crashId = query.value("crash_id").toString();
            c.traceId = query.value("trace_id").toString();
            c.layer = stringToLayerType(query.value("layer").toString());
            c.serviceName = query.value("service_name").toString();
            c.errorMessage = query.value("error_message").toString();
            c.occurrenceCount = query.value("occurrence_count").toInt();
            c.isResolved = query.value("is_resolved").toBool();
            c.timestamp = query.value("last_seen").toDateTime();
            crashes.push_back(c);
        }
    }
    return crashes;
}

std::vector<CrashEvent> CrashRepository::getCrashesByLayer(LayerType layer) {
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery query(db);
    query.prepare("SELECT * FROM crash_events WHERE layer = :layer ORDER BY last_seen DESC");
    query.bindValue(":layer", layerTypeToString(layer));

    std::vector<CrashEvent> crashes;
    if (query.exec()) {
        while (query.next()) {
            CrashEvent c;
            c.crashId = query.value("crash_id").toString();
            c.layer = stringToLayerType(query.value("layer").toString());
            c.serviceName = query.value("service_name").toString();
            c.errorMessage = query.value("error_message").toString();
            c.occurrenceCount = query.value("occurrence_count").toInt();
            crashes.push_back(c);
        }
    }
    return crashes;
}

std::vector<CrashEvent> CrashRepository::getUnresolvedCrashes() {
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery query(db);
    query.exec("SELECT * FROM crash_events WHERE is_resolved = false ORDER BY last_seen DESC");

    std::vector<CrashEvent> crashes;
    while (query.next()) {
        CrashEvent c;
        c.crashId = query.value("crash_id").toString();
        c.layer = stringToLayerType(query.value("layer").toString());
        c.serviceName = query.value("service_name").toString();
        c.errorMessage = query.value("error_message").toString();
        c.occurrenceCount = query.value("occurrence_count").toInt();
        crashes.push_back(c);
    }
    return crashes;
}

bool CrashRepository::resolveCrash(const QString& crashId) {
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery query(db);
    query.prepare("UPDATE crash_events SET is_resolved = true, resolved_at = NOW() WHERE crash_id = :id");
    query.bindValue(":id", crashId);
    return query.exec();
}

CrashSummary CrashRepository::getCrashSummary(const QDateTime& start, const QDateTime& end) {
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    CrashSummary summary;
    summary.periodStart = start;
    summary.periodEnd = end;

    QSqlQuery query(db);
    query.prepare(R"(
        SELECT COUNT(*) as total, COUNT(DISTINCT crash_id) as unique_crashes,
               COUNT(CASE WHEN is_resolved THEN 1 END) as resolved
        FROM crash_events WHERE first_seen BETWEEN :start AND :end
    )");
    query.bindValue(":start", start);
    query.bindValue(":end", end);

    if (query.exec() && query.next()) {
        summary.totalCrashes = query.value("total").toInt();
        summary.uniqueCrashes = query.value("unique_crashes").toInt();
        summary.resolvedCrashes = query.value("resolved").toInt();
        summary.unresolvedCrashes = summary.totalCrashes - summary.resolvedCrashes;
    }
    return summary;
}

bool CrashRepository::saveAnomalyEvent(const AnomalyEvent& anomaly) {
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery query(db);
    query.prepare(R"(
        INSERT INTO anomaly_events (anomaly_id, trace_id, layer, metric_name,
            expected_value, actual_value, deviation_percent, confidence, severity, description)
        VALUES (:id, :trace_id, :layer, :metric, :expected, :actual, :deviation,
                :confidence, :severity, :description)
    )");

    query.bindValue(":id", anomaly.anomalyId);
    query.bindValue(":trace_id", anomaly.traceId);
    query.bindValue(":layer", layerTypeToString(anomaly.layer));
    query.bindValue(":metric", anomaly.metricName);
    query.bindValue(":expected", anomaly.expectedValue);
    query.bindValue(":actual", anomaly.actualValue);
    query.bindValue(":deviation", anomaly.deviationPercent);
    query.bindValue(":confidence", anomaly.confidence);
    QString sevStr;
    switch (anomaly.severity) {
        case AnomalyEvent::Severity::Low: sevStr = "low"; break;
        case AnomalyEvent::Severity::Medium: sevStr = "medium"; break;
        case AnomalyEvent::Severity::High: sevStr = "high"; break;
        case AnomalyEvent::Severity::Critical: sevStr = "critical"; break;
    }
    query.bindValue(":severity", sevStr);
    query.bindValue(":description", anomaly.description);

    return query.exec();
}

std::vector<AnomalyEvent> CrashRepository::getRecentAnomalies(int limit) {
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery query(db);
    query.prepare("SELECT * FROM anomaly_events ORDER BY detected_at DESC LIMIT :limit");
    query.bindValue(":limit", limit);

    std::vector<AnomalyEvent> anomalies;
    if (query.exec()) {
        while (query.next()) {
            AnomalyEvent a;
            a.anomalyId = query.value("anomaly_id").toString();
            a.traceId = query.value("trace_id").toString();
            a.layer = stringToLayerType(query.value("layer").toString());
            a.metricName = query.value("metric_name").toString();
            a.expectedValue = query.value("expected_value").toDouble();
            a.actualValue = query.value("actual_value").toDouble();
            a.deviationPercent = query.value("deviation_percent").toDouble();
            a.confidence = query.value("confidence").toDouble();
            a.detectedAt = query.value("detected_at").toDateTime();
            a.description = query.value("description").toString();
            anomalies.push_back(a);
        }
    }
    return anomalies;
}

std::vector<AnomalyEvent> CrashRepository::getAnomaliesByLayer(LayerType layer) {
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery query(db);
    query.prepare("SELECT * FROM anomaly_events WHERE layer = :layer ORDER BY detected_at DESC");
    query.bindValue(":layer", layerTypeToString(layer));

    std::vector<AnomalyEvent> anomalies;
    if (query.exec()) {
        while (query.next()) {
            AnomalyEvent a;
            a.anomalyId = query.value("anomaly_id").toString();
            a.layer = stringToLayerType(query.value("layer").toString());
            a.metricName = query.value("metric_name").toString();
            a.deviationPercent = query.value("deviation_percent").toDouble();
            a.detectedAt = query.value("detected_at").toDateTime();
            anomalies.push_back(a);
        }
    }
    return anomalies;
}

} // namespace AutoTV
