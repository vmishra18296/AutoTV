#include "trace_controller.h"

namespace AutoTV {

TraceController::TraceController(TraceEngine* engine, RootCauseAnalyzer* rca,
                                 QObject* parent)
    : QObject(parent), m_engine(engine), m_rca(rca) {

    connect(m_engine, &TraceEngine::newTraceAvailable,
            this, &TraceController::onNewTrace);

    refreshTraces();
}

void TraceController::setSelectedTraceId(const QString& traceId) {
    if (m_selectedTraceId != traceId) {
        m_selectedTraceId = traceId;
        emit selectedTraceChanged();
    }
}

QJsonObject TraceController::getTraceDetail(const QString& traceId) {
    return m_engine->getTraceDetail(traceId);
}

QJsonObject TraceController::analyzeRootCause(const QString& traceId) {
    return m_rca->analyzeTrace(traceId);
}

void TraceController::refreshTraces() {
    m_recentTraces = m_engine->getRecentTraces(100);
    m_activeTraceCount = m_recentTraces.size();

    // Count errors
    int errors = 0;
    for (const auto& t : m_recentTraces) {
        if (t.toObject()["status"].toString() != "success") {
            errors++;
        }
    }
    m_errorCount = errors;

    emit recentTracesChanged();
    emit activeTraceCountChanged();
    emit errorCountChanged();
}

QJsonArray TraceController::searchTraces(const QString& query) {
    return m_engine->searchTraces(query);
}

QJsonArray TraceController::filterByStatus(const QString& status) {
    QJsonArray filtered;
    for (const auto& t : m_recentTraces) {
        if (t.toObject()["status"].toString() == status) {
            filtered.append(t);
        }
    }
    return filtered;
}

QJsonArray TraceController::filterByLayer(const QString& layer) {
    // Traces that have at least one span in the specified layer
    QJsonArray filtered;
    for (const auto& t : m_recentTraces) {
        auto detail = m_engine->getTraceDetail(t.toObject()["traceId"].toString());
        auto spans = detail["spans"].toArray();
        for (const auto& s : spans) {
            if (s.toObject()["layer"].toString() == layer) {
                filtered.append(t);
                break;
            }
        }
    }
    return filtered;
}

void TraceController::onNewTrace(const QJsonObject& traceSummary) {
    m_recentTraces.prepend(traceSummary);
    if (m_recentTraces.size() > 100) {
        m_recentTraces.removeLast();
    }
    m_activeTraceCount = m_recentTraces.size();
    if (traceSummary["status"].toString() != "success") {
        m_errorCount++;
        emit errorCountChanged();
    }
    emit recentTracesChanged();
    emit activeTraceCountChanged();
    emit newTraceReceived(traceSummary);
}

} // namespace AutoTV
