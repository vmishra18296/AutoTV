#pragma once

#include <QObject>
#include "websocket_server.h"
#include "../services/trace_engine/trace_engine.h"

namespace AutoTV {

/**
 * @brief Handles real-time trace streaming over WebSocket
 */
class TraceStreamHandler : public QObject {
    Q_OBJECT

public:
    explicit TraceStreamHandler(WebSocketServer* wsServer, TraceEngine* engine,
                                QObject* parent = nullptr);

    void startStreaming();
    void stopStreaming();

private:
    WebSocketServer* m_wsServer;
    TraceEngine* m_engine;
    bool m_streaming{false};
};

} // namespace AutoTV
