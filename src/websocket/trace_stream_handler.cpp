#include "trace_stream_handler.h"

namespace AutoTV {

TraceStreamHandler::TraceStreamHandler(WebSocketServer* wsServer, TraceEngine* engine,
                                       QObject* parent)
    : QObject(parent), m_wsServer(wsServer), m_engine(engine) {}

void TraceStreamHandler::startStreaming() {
    m_streaming = true;

    connect(m_engine, &TraceEngine::newTraceAvailable,
            this, [this](const QJsonObject& summary) {
        if (m_streaming) {
            m_wsServer->broadcast("trace.new", summary);
        }
    });

    connect(m_engine, &TraceEngine::spanRecorded,
            this, [this](const QJsonObject& spanData) {
        if (m_streaming) {
            m_wsServer->broadcast("trace.span", spanData);
        }
    });

    connect(m_engine, &TraceEngine::traceCompleted,
            this, [this](const QJsonObject& traceData) {
        if (m_streaming) {
            m_wsServer->broadcast("trace.completed", traceData);
        }
    });
}

void TraceStreamHandler::stopStreaming() {
    m_streaming = false;
    disconnect(m_engine, nullptr, this, nullptr);
}

} // namespace AutoTV
