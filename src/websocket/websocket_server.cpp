#include "websocket_server.h"
#include "../core/logging/structured_logger.h"
#include <algorithm>

namespace AutoTV {

WebSocketServer::WebSocketServer(quint16 port, QObject* parent)
    : QObject(parent), m_port(port) {
    m_server = std::make_unique<QWebSocketServer>(
        QStringLiteral("AutoTV-WS"),
        QWebSocketServer::NonSecureMode,
        this);
}

WebSocketServer::~WebSocketServer() {
    stop();
}

bool WebSocketServer::start() {
    if (!m_server->listen(QHostAddress::Any, m_port)) {
        StructuredLogger::instance().error(
            QString("WebSocket server failed to start on port %1: %2")
                .arg(m_port).arg(m_server->errorString()));
        return false;
    }

    connect(m_server.get(), &QWebSocketServer::newConnection,
            this, &WebSocketServer::onNewConnection);

    StructuredLogger::instance().info(
        QString("WebSocket server listening on port %1").arg(m_port));
    return true;
}

void WebSocketServer::stop() {
    for (auto* client : m_clients) {
        client->close();
    }
    m_clients.clear();
    m_server->close();
}

bool WebSocketServer::isListening() const {
    return m_server->isListening();
}

void WebSocketServer::broadcast(const QString& channel, const QJsonObject& data) {
    QJsonObject msg = createMessage(channel, data);
    QByteArray payload = QJsonDocument(msg).toJson(QJsonDocument::Compact);

    for (auto* client : m_clients) {
        if (client->isValid()) {
            client->sendTextMessage(QString::fromUtf8(payload));
        }
    }
}

void WebSocketServer::sendToClient(QWebSocket* client, const QString& channel,
                                    const QJsonObject& data) {
    if (client && client->isValid()) {
        QJsonObject msg = createMessage(channel, data);
        client->sendTextMessage(
            QString::fromUtf8(QJsonDocument(msg).toJson(QJsonDocument::Compact)));
    }
}

void WebSocketServer::onNewConnection() {
    QWebSocket* socket = m_server->nextPendingConnection();
    if (!socket) return;

    connect(socket, &QWebSocket::textMessageReceived,
            this, &WebSocketServer::onTextMessageReceived);
    connect(socket, &QWebSocket::disconnected,
            this, &WebSocketServer::onClientDisconnected);

    m_clients.push_back(socket);

    QString clientInfo = QString("%1:%2")
        .arg(socket->peerAddress().toString())
        .arg(socket->peerPort());

    StructuredLogger::instance().info(
        QString("WebSocket client connected: %1 (total: %2)")
            .arg(clientInfo).arg(m_clients.size()));

    emit clientConnected(clientInfo);

    // Send welcome message
    QJsonObject welcome;
    welcome["server"] = "AutoTV Observability Platform";
    welcome["version"] = "1.0.0";
    welcome["timestamp"] = QDateTime::currentDateTimeUtc().toString(Qt::ISODateWithMs);
    sendToClient(socket, "system.welcome", welcome);
}

void WebSocketServer::onClientDisconnected() {
    QWebSocket* socket = qobject_cast<QWebSocket*>(sender());
    if (!socket) return;

    auto it = std::find(m_clients.begin(), m_clients.end(), socket);
    if (it != m_clients.end()) {
        m_clients.erase(it);
    }

    QString clientInfo = QString("%1:%2")
        .arg(socket->peerAddress().toString())
        .arg(socket->peerPort());

    emit clientDisconnected(clientInfo);
    socket->deleteLater();
}

void WebSocketServer::onTextMessageReceived(const QString& message) {
    QJsonDocument doc = QJsonDocument::fromJson(message.toUtf8());
    if (!doc.isObject()) return;

    QJsonObject msg = doc.object();
    QString channel = msg["channel"].toString();
    QJsonObject data = msg["data"].toObject();

    emit messageReceived(channel, data);
}

QJsonObject WebSocketServer::createMessage(const QString& channel, const QJsonObject& data) {
    QJsonObject msg;
    msg["channel"] = channel;
    msg["data"] = data;
    msg["timestamp"] = QDateTime::currentDateTimeUtc().toString(Qt::ISODateWithMs);
    return msg;
}

} // namespace AutoTV
