#include "replay_controller.h"

namespace AutoTV {

ReplayController::ReplayController(TraceReplayEngine* engine, QObject* parent)
    : QObject(parent), m_engine(engine) {

    connect(m_engine, &TraceReplayEngine::playbackStateChanged,
            this, &ReplayController::playStateChanged);
    connect(m_engine, &TraceReplayEngine::playbackSpeedChanged,
            this, &ReplayController::speedChanged);
    connect(m_engine, &TraceReplayEngine::currentIndexChanged,
            this, [this]() { emit indexChanged(); emit spanChanged(); });
    connect(m_engine, &TraceReplayEngine::traceLoaded,
            this, &ReplayController::traceLoaded);
    connect(m_engine, &TraceReplayEngine::replayCompleted,
            this, &ReplayController::replayDone);
}

} // namespace AutoTV
