#pragma once

#include <QObject>
#include <QWebSocketServer>
#include <QWebSocket>
#include <QJsonObject>
#include <QJsonDocument>
#include <vector>
#include <memory>

namespace AutoTV {

/**
 * @brief WebSocket server for real-time log and trace streaming
 * Provides live updates to connected dashboard clients
 */
class WebSocketServer : public QObject {
    Q_OBJECT

public:
    explicit WebSocketServer(quint16 port = 8765, QObject* parent = nullptr);
    ~WebSocketServer() override;

    bool start();
    void stop();

    /**
     * @brief Broadcast a message to all connected clients
     */
    void broadcast(const QString& channel, const QJsonObject& data);

    /**
     * @brief Send to specific client
     */
    void sendToClient(QWebSocket* client, const QString& channel, const QJsonObject& data);

    /**
     * @brief Get connected client count
     */
    [[nodiscard]] int clientCount() const { return static_cast<int>(m_clients.size()); }

    [[nodiscard]] bool isListening() const;

signals:
    void clientConnected(const QString& clientInfo);
    void clientDisconnected(const QString& clientInfo);
    void messageReceived(const QString& channel, const QJsonObject& data);

private slots:
    void onNewConnection();
    void onClientDisconnected();
    void onTextMessageReceived(const QString& message);

private:
    std::unique_ptr<QWebSocketServer> m_server;
    std::vector<QWebSocket*> m_clients;
    quint16 m_port;

    QJsonObject createMessage(const QString& channel, const QJsonObject& data);
};

} // namespace AutoTV
