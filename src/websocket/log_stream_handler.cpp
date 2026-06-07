#include "log_stream_handler.h"

namespace AutoTV {

LogStreamHandler::LogStreamHandler(WebSocketServer* wsServer, QObject* parent)
    : QObject(parent), m_wsServer(wsServer) {}

void LogStreamHandler::startStreaming() {
    m_streaming = true;
    connect(&StructuredLogger::instance(), &StructuredLogger::logEmitted,
            this, &LogStreamHandler::onLogEmitted);
}

void LogStreamHandler::stopStreaming() {
    m_streaming = false;
    disconnect(&StructuredLogger::instance(), &StructuredLogger::logEmitted,
               this, &LogStreamHandler::onLogEmitted);
}

void LogStreamHandler::onLogEmitted(const LogEntry& entry) {
    if (m_streaming && m_wsServer) {
        m_wsServer->broadcast("log.stream", entry.toJson());
    }
}

} // namespace AutoTV
