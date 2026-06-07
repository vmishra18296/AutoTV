#pragma once

#include <vector>
#include <optional>
#include <QString>
#include <QDateTime>
#include <QJsonObject>

namespace AutoTV {

struct Session {
    QString sessionId;
    QString sessionName;
    QDateTime startTime;
    QDateTime endTime;
    int traceCount{0};
    int errorCount{0};
    QJsonObject metadata;
};

class ISessionRepository {
public:
    virtual ~ISessionRepository() = default;

    virtual bool saveSession(const Session& session) = 0;
    virtual std::optional<Session> getSessionById(const QString& sessionId) = 0;
    virtual std::vector<Session> getRecentSessions(int limit = 20) = 0;
    virtual bool updateSession(const Session& session) = 0;
};

} // namespace AutoTV
