#pragma once

#include <QObject>
#include <QJsonArray>
#include <QJsonObject>
#include <QQmlEngine>
#include <memory>
#include "../services/trace_engine/trace_engine.h"
#include "../services/rca_engine/root_cause_analyzer.h"
#include "../services/anomaly_engine/anomaly_detector.h"

namespace AutoTV {

/**
 * @brief ViewModel for the Real-time Trace Monitor dashboard
 * Exposes trace data to QML via properties and invokable methods
 */
class TraceController : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Created in C++")
    Q_PROPERTY(QJsonArray recentTraces READ recentTraces NOTIFY recentTracesChanged)
    Q_PROPERTY(int activeTraceCount READ activeTraceCount NOTIFY activeTraceCountChanged)
    Q_PROPERTY(int errorCount READ errorCount NOTIFY errorCountChanged)
    Q_PROPERTY(QString selectedTraceId READ selectedTraceId WRITE setSelectedTraceId NOTIFY selectedTraceChanged)

public:
    explicit TraceController(TraceEngine* engine, RootCauseAnalyzer* rca,
                             QObject* parent = nullptr);

    [[nodiscard]] QJsonArray recentTraces() const { return m_recentTraces; }
    [[nodiscard]] int activeTraceCount() const { return m_activeTraceCount; }
    [[nodiscard]] int errorCount() const { return m_errorCount; }
    [[nodiscard]] QString selectedTraceId() const { return m_selectedTraceId; }

    void setSelectedTraceId(const QString& traceId);

    Q_INVOKABLE QJsonObject getTraceDetail(const QString& traceId);
    Q_INVOKABLE QJsonObject analyzeRootCause(const QString& traceId);
    Q_INVOKABLE void refreshTraces();
    Q_INVOKABLE QJsonArray searchTraces(const QString& query);
    Q_INVOKABLE QJsonArray filterByStatus(const QString& status);
    Q_INVOKABLE QJsonArray filterByLayer(const QString& layer);

signals:
    void recentTracesChanged();
    void activeTraceCountChanged();
    void errorCountChanged();
    void selectedTraceChanged();
    void newTraceReceived(const QJsonObject& trace);

private slots:
    void onNewTrace(const QJsonObject& traceSummary);

private:
    TraceEngine* m_engine;
    RootCauseAnalyzer* m_rca;
    QJsonArray m_recentTraces;
    int m_activeTraceCount{0};
    int m_errorCount{0};
    QString m_selectedTraceId;
};

} // namespace AutoTV
