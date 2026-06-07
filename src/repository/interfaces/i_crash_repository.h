#pragma once

#include <vector>
#include <optional>
#include "../../core/models/crash_models.h"

namespace AutoTV {

/**
 * @brief Repository interface for crash events
 */
class ICrashRepository {
public:
    virtual ~ICrashRepository() = default;

    virtual bool saveCrashEvent(const CrashEvent& crash) = 0;
    virtual std::optional<CrashEvent> getCrashById(const QString& crashId) = 0;
    virtual std::vector<CrashEvent> getRecentCrashes(int limit = 50) = 0;
    virtual std::vector<CrashEvent> getCrashesByLayer(LayerType layer) = 0;
    virtual std::vector<CrashEvent> getUnresolvedCrashes() = 0;
    virtual bool resolveCrash(const QString& crashId) = 0;
    virtual CrashSummary getCrashSummary(const QDateTime& start, const QDateTime& end) = 0;

    virtual bool saveAnomalyEvent(const AnomalyEvent& anomaly) = 0;
    virtual std::vector<AnomalyEvent> getRecentAnomalies(int limit = 50) = 0;
    virtual std::vector<AnomalyEvent> getAnomaliesByLayer(LayerType layer) = 0;
};

} // namespace AutoTV
