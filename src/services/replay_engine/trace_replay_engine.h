#pragma once

#include <QObject>
#include <QTimer>
#include <QJsonObject>
#include <QJsonArray>
#include <memory>
#include <vector>
#include "../../core/models/trace_models.h"
#include "../../repository/interfaces/i_trace_repository.h"

namespace AutoTV {

/**
 * @brief Trace replay engine
 * Replays recorded traces with configurable speed for analysis
 */
class TraceReplayEngine : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool isPlaying READ isPlaying NOTIFY playbackStateChanged)
    Q_PROPERTY(double playbackSpeed READ playbackSpeed WRITE setPlaybackSpeed NOTIFY playbackSpeedChanged)
    Q_PROPERTY(int currentIndex READ currentIndex NOTIFY currentIndexChanged)
    Q_PROPERTY(int totalSpans READ totalSpans NOTIFY traceLoaded)

public:
    explicit TraceReplayEngine(std::shared_ptr<ITraceRepository> repository,
                               QObject* parent = nullptr);
    ~TraceReplayEngine() override;

    /**
     * @brief Load a trace for replay
     */
    Q_INVOKABLE bool loadTrace(const QString& traceId);

    /**
     * @brief Load a session for replay (multiple traces)
     */
    Q_INVOKABLE bool loadSession(const QString& sessionId);

    /**
     * @brief Playback controls
     */
    Q_INVOKABLE void play();
    Q_INVOKABLE void pause();
    Q_INVOKABLE void stop();
    Q_INVOKABLE void stepForward();
    Q_INVOKABLE void stepBackward();
    Q_INVOKABLE void seekTo(int index);

    Q_INVOKABLE void setPlaybackSpeed(double speed);
    [[nodiscard]] double playbackSpeed() const { return m_playbackSpeed; }
    [[nodiscard]] bool isPlaying() const { return m_isPlaying; }
    [[nodiscard]] int currentIndex() const { return m_currentIndex; }
    [[nodiscard]] int totalSpans() const { return static_cast<int>(m_replaySpans.size()); }

    /**
     * @brief Get current span data for display
     */
    Q_INVOKABLE QJsonObject getCurrentSpanData() const;

    /**
     * @brief Get all spans up to current position (for timeline)
     */
    Q_INVOKABLE QJsonArray getTimelineUpToCurrent() const;

signals:
    void traceLoaded(int spanCount);
    void playbackStateChanged(bool isPlaying);
    void playbackSpeedChanged(double speed);
    void currentIndexChanged(int index);
    void spanReplayed(const QJsonObject& spanData);
    void replayCompleted();

private slots:
    void onTimerTick();

private:
    std::shared_ptr<ITraceRepository> m_repository;
    std::vector<Span> m_replaySpans;
    QTimer m_timer;
    int m_currentIndex{0};
    double m_playbackSpeed{1.0};
    bool m_isPlaying{false};
};

} // namespace AutoTV
