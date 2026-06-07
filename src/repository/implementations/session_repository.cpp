#include "session_repository.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QJsonDocument>

namespace AutoTV {

SessionRepository::SessionRepository(const QString& connectionName)
    : m_connectionName(connectionName) {}

bool SessionRepository::saveSession(const Session& session) {
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery query(db);
    query.prepare(R"(
        INSERT INTO sessions (session_id, session_name, start_time, end_time,
            trace_count, error_count, metadata)
        VALUES (:session_id, :name, :start, :end, :trace_count, :error_count, :metadata::jsonb)
        ON CONFLICT (session_id) DO UPDATE SET
            end_time = EXCLUDED.end_time,
            trace_count = EXCLUDED.trace_count,
            error_count = EXCLUDED.error_count
    )");
    query.bindValue(":session_id", session.sessionId);
    query.bindValue(":name", session.sessionName);
    query.bindValue(":start", session.startTime);
    query.bindValue(":end", session.endTime);
    query.bindValue(":trace_count", session.traceCount);
    query.bindValue(":error_count", session.errorCount);
    query.bindValue(":metadata", QString(QJsonDocument(session.metadata).toJson(QJsonDocument::Compact)));
    return query.exec();
}

std::optional<Session> SessionRepository::getSessionById(const QString& sessionId) {
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery query(db);
    query.prepare("SELECT * FROM sessions WHERE session_id = :id");
    query.bindValue(":id", sessionId);

    if (query.exec() && query.next()) {
        Session s;
        s.sessionId = query.value("session_id").toString();
        s.sessionName = query.value("session_name").toString();
        s.startTime = query.value("start_time").toDateTime();
        s.endTime = query.value("end_time").toDateTime();
        s.traceCount = query.value("trace_count").toInt();
        s.errorCount = query.value("error_count").toInt();
        return s;
    }
    return std::nullopt;
}

std::vector<Session> SessionRepository::getRecentSessions(int limit) {
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery query(db);
    query.prepare("SELECT * FROM sessions ORDER BY start_time DESC LIMIT :limit");
    query.bindValue(":limit", limit);

    std::vector<Session> sessions;
    if (query.exec()) {
        while (query.next()) {
            Session s;
            s.sessionId = query.value("session_id").toString();
            s.sessionName = query.value("session_name").toString();
            s.startTime = query.value("start_time").toDateTime();
            s.endTime = query.value("end_time").toDateTime();
            s.traceCount = query.value("trace_count").toInt();
            s.errorCount = query.value("error_count").toInt();
            sessions.push_back(s);
        }
    }
    return sessions;
}

bool SessionRepository::updateSession(const Session& session) {
    return saveSession(session); // UPSERT handles updates
}

} // namespace AutoTV
