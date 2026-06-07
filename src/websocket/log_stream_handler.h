#pragma once

#include <QObject>
#include "websocket_server.h"
#include "../core/logging/structured_logger.h"

namespace AutoTV {

/**
 * @brief Handles real-time log streaming over WebSocket
 */
class LogStreamHandler : public QObject {
    Q_OBJECT

public:
    explicit LogStreamHandler(WebSocketServer* wsServer, QObject* parent = nullptr);

    void startStreaming();
    void stopStreaming();

private slots:
    void onLogEmitted(const LogEntry& entry);

private:
    WebSocketServer* m_wsServer;
    bool m_streaming{false};
};

} // namespace AutoTV
