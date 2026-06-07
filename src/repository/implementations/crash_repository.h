#pragma once
#include "../interfaces/i_crash_repository.h"
#include <QSqlDatabase>

namespace AutoTV {

class CrashRepository : public ICrashRepository {
public:
    explicit CrashRepository(const QString& connectionName = "autotv_main");

    bool saveCrashEvent(const CrashEvent& crash) override;
    std::optional<CrashEvent> getCrashById(const QString& crashId) override;
    std::vector<CrashEvent> getRecentCrashes(int limit = 50) override;
    std::vector<CrashEvent> getCrashesByLayer(LayerType layer) override;
    std::vector<CrashEvent> getUnresolvedCrashes() override;
    bool resolveCrash(const QString& crashId) override;
    CrashSummary getCrashSummary(const QDateTime& start, const QDateTime& end) override;

    bool saveAnomalyEvent(const AnomalyEvent& anomaly) override;
    std::vector<AnomalyEvent> getRecentAnomalies(int limit = 50) override;
    std::vector<AnomalyEvent> getAnomaliesByLayer(LayerType layer) override;

private:
    QString m_connectionName;
};

} // namespace AutoTV
