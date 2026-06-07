#include "trace_replay_engine.h"
#include "../../core/logging/structured_logger.h"

namespace AutoTV {

TraceReplayEngine::TraceReplayEngine(std::shared_ptr<ITraceRepository> repository,
                                     QObject* parent)
    : QObject(parent), m_repository(std::move(repository)) {
    connect(&m_timer, &QTimer::timeout, this, &TraceReplayEngine::onTimerTick);
}

TraceReplayEngine::~TraceReplayEngine() {
    stop();
}

bool TraceReplayEngine::loadTrace(const QString& traceId) {
    stop();
    m_replaySpans.clear();

    auto trace = m_repository->getTraceById(traceId);
    if (!trace) {
        StructuredLogger::instance().warn(QString("Replay: trace not found: %1").arg(traceId));
        return false;
    }

    m_replaySpans = trace->spans;
    m_currentIndex = 0;

    StructuredLogger::instance().info(
        QString("Replay: loaded trace %1 with %2 spans")
            .arg(traceId).arg(m_replaySpans.size()));

    emit traceLoaded(static_cast<int>(m_replaySpans.size()));
    return true;
}

bool TraceReplayEngine::loadSession(const QString& sessionId) {
    stop();
    m_replaySpans.clear();

    // Load all traces for this session
    auto traces = m_repository->getRecentTraces(1000); // Get session traces
    for (const auto& summary : traces) {
        auto trace = m_repository->getTraceById(summary.traceId);
        if (trace && trace->sessionId == sessionId) {
            for (const auto& span : trace->spans) {
                m_replaySpans.push_back(span);
            }
        }
    }

    if (m_replaySpans.empty()) {
        return false;
    }

    // Sort by start time
    std::sort(m_replaySpans.begin(), m_replaySpans.end(),
              [](const Span& a, const Span& b) { return a.startTime < b.startTime; });

    m_currentIndex = 0;
    emit traceLoaded(static_cast<int>(m_replaySpans.size()));
    return true;
}

void TraceReplayEngine::play() {
    if (m_replaySpans.empty() || m_currentIndex >= static_cast<int>(m_replaySpans.size())) {
        return;
    }

    m_isPlaying = true;

    // Calculate interval based on actual time differences and playback speed
    int intervalMs = 500; // Default 500ms between spans
    if (m_currentIndex < static_cast<int>(m_replaySpans.size()) - 1) {
        qint64 timeDiff = m_replaySpans[m_currentIndex].startTime.msecsTo(
            m_replaySpans[m_currentIndex + 1].startTime);
        intervalMs = static_cast<int>(std::max(50LL, timeDiff) / m_playbackSpeed);
        intervalMs = std::min(intervalMs, 2000); // Cap at 2 seconds
    }

    m_timer.start(intervalMs);
    emit playbackStateChanged(true);
}

void TraceReplayEngine::pause() {
    m_isPlaying = false;
    m_timer.stop();
    emit playbackStateChanged(false);
}

void TraceReplayEngine::stop() {
    m_isPlaying = false;
    m_timer.stop();
    m_currentIndex = 0;
    emit playbackStateChanged(false);
    emit currentIndexChanged(0);
}

void TraceReplayEngine::stepForward() {
    if (m_currentIndex < static_cast<int>(m_replaySpans.size()) - 1) {
        m_currentIndex++;
        emit currentIndexChanged(m_currentIndex);
        emit spanReplayed(getCurrentSpanData());
    }
}

void TraceReplayEngine::stepBackward() {
    if (m_currentIndex > 0) {
        m_currentIndex--;
        emit currentIndexChanged(m_currentIndex);
        emit spanReplayed(getCurrentSpanData());
    }
}

void TraceReplayEngine::seekTo(int index) {
    if (index >= 0 && index < static_cast<int>(m_replaySpans.size())) {
        m_currentIndex = index;
        emit currentIndexChanged(m_currentIndex);
        emit spanReplayed(getCurrentSpanData());
    }
}

void TraceReplayEngine::setPlaybackSpeed(double speed) {
    m_playbackSpeed = std::clamp(speed, 0.1, 10.0);
    emit playbackSpeedChanged(m_playbackSpeed);
    if (m_isPlaying) {
        pause();
        play(); // Restart with new speed
    }
}

QJsonObject TraceReplayEngine::getCurrentSpanData() const {
    if (m_currentIndex >= 0 && m_currentIndex < static_cast<int>(m_replaySpans.size())) {
        QJsonObject data = m_replaySpans[m_currentIndex].toJson();
        data["replayIndex"] = m_currentIndex;
        data["totalSpans"] = static_cast<int>(m_replaySpans.size());
        data["progress"] = static_cast<double>(m_currentIndex) / m_replaySpans.size();
        return data;
    }
    return {};
}

QJsonArray TraceReplayEngine::getTimelineUpToCurrent() const {
    QJsonArray timeline;
    int end = std::min(m_currentIndex + 1, static_cast<int>(m_replaySpans.size()));
    for (int i = 0; i < end; ++i) {
        timeline.append(m_replaySpans[i].toJson());
    }
    return timeline;
}

void TraceReplayEngine::onTimerTick() {
    if (m_currentIndex >= static_cast<int>(m_replaySpans.size()) - 1) {
        pause();
        emit replayCompleted();
        return;
    }

    m_currentIndex++;
    emit currentIndexChanged(m_currentIndex);
    emit spanReplayed(getCurrentSpanData());

    // Update timer interval for next span
    if (m_currentIndex < static_cast<int>(m_replaySpans.size()) - 1) {
        qint64 timeDiff = m_replaySpans[m_currentIndex].startTime.msecsTo(
            m_replaySpans[m_currentIndex + 1].startTime);
        int intervalMs = static_cast<int>(std::max(50LL, timeDiff) / m_playbackSpeed);
        intervalMs = std::min(intervalMs, 2000);
        m_timer.setInterval(intervalMs);
    }
}

} // namespace AutoTV
