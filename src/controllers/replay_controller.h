#pragma once
#include <QObject>
#include <QQmlEngine>
#include <QJsonObject>
#include <QJsonArray>
#include "../services/replay_engine/trace_replay_engine.h"

namespace AutoTV {

class ReplayController : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Created in C++")
    Q_PROPERTY(bool isPlaying READ isPlaying NOTIFY playStateChanged)
    Q_PROPERTY(double speed READ speed WRITE setSpeed NOTIFY speedChanged)
    Q_PROPERTY(int currentIndex READ currentIndex NOTIFY indexChanged)
    Q_PROPERTY(int totalSpans READ totalSpans NOTIFY traceLoaded)
    Q_PROPERTY(QJsonObject currentSpan READ currentSpan NOTIFY spanChanged)

public:
    explicit ReplayController(TraceReplayEngine* engine, QObject* parent = nullptr);

    [[nodiscard]] bool isPlaying() const { return m_engine->isPlaying(); }
    [[nodiscard]] double speed() const { return m_engine->playbackSpeed(); }
    [[nodiscard]] int currentIndex() const { return m_engine->currentIndex(); }
    [[nodiscard]] int totalSpans() const { return m_engine->totalSpans(); }
    [[nodiscard]] QJsonObject currentSpan() const { return m_engine->getCurrentSpanData(); }

    void setSpeed(double speed) { m_engine->setPlaybackSpeed(speed); }

    Q_INVOKABLE bool loadTrace(const QString& traceId) { return m_engine->loadTrace(traceId); }
    Q_INVOKABLE void play() { m_engine->play(); }
    Q_INVOKABLE void pause() { m_engine->pause(); }
    Q_INVOKABLE void stop() { m_engine->stop(); }
    Q_INVOKABLE void stepForward() { m_engine->stepForward(); }
    Q_INVOKABLE void stepBackward() { m_engine->stepBackward(); }
    Q_INVOKABLE void seekTo(int idx) { m_engine->seekTo(idx); }
    Q_INVOKABLE QJsonArray getTimeline() { return m_engine->getTimelineUpToCurrent(); }

signals:
    void playStateChanged();
    void speedChanged();
    void indexChanged();
    void traceLoaded();
    void spanChanged();
    void replayDone();

private:
    TraceReplayEngine* m_engine;
};

} // namespace AutoTV
