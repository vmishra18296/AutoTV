#pragma once
#include "../interfaces/i_session_repository.h"
#include <QSqlDatabase>

namespace AutoTV {

class SessionRepository : public ISessionRepository {
public:
    explicit SessionRepository(const QString& connectionName = "autotv_main");

    bool saveSession(const Session& session) override;
    std::optional<Session> getSessionById(const QString& sessionId) override;
    std::vector<Session> getRecentSessions(int limit = 20) override;
    bool updateSession(const Session& session) override;

private:
    QString m_connectionName;
};

} // namespace AutoTV
