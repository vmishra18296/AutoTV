#include <QtTest>
#include <QWebSocket>
#include "websocket/websocket_server.h"

using namespace AutoTV;

class TestWebSocketIntegration : public QObject {
    Q_OBJECT

private slots:
    void testServerStartStop() {
        WebSocketServer server(19876);
        QVERIFY(server.start());
        QVERIFY(server.isListening());
        QCOMPARE(server.clientCount(), 0);
        server.stop();
        QVERIFY(!server.isListening());
    }

    void testClientConnection() {
        WebSocketServer server(19877);
        QVERIFY(server.start());

        QSignalSpy connectedSpy(&server, &WebSocketServer::clientConnected);

        QWebSocket client;
        client.open(QUrl("ws://localhost:19877"));

        // Wait for connection
        QVERIFY(QTest::qWaitFor([&]() { return connectedSpy.count() > 0; }, 3000));
        QCOMPARE(server.clientCount(), 1);

        client.close();
        server.stop();
    }

    void testBroadcastMessage() {
        WebSocketServer server(19878);
        QVERIFY(server.start());

        QWebSocket client;
        QSignalSpy msgSpy(&client, &QWebSocket::textMessageReceived);
        client.open(QUrl("ws://localhost:19878"));

        QVERIFY(QTest::qWaitFor([&]() { return server.clientCount() > 0; }, 3000));

        // Wait for welcome message
        QVERIFY(QTest::qWaitFor([&]() { return msgSpy.count() > 0; }, 2000));

        // Broadcast a trace event
        QJsonObject data;
        data["traceId"] = "test123";
        data["status"] = "success";
        server.broadcast("trace.new", data);

        QVERIFY(QTest::qWaitFor([&]() { return msgSpy.count() > 1; }, 2000));

        // Verify message content
        auto lastMsg = msgSpy.last().first().toString();
        QVERIFY(lastMsg.contains("trace.new"));
        QVERIFY(lastMsg.contains("test123"));

        client.close();
        server.stop();
    }

    void testMultipleClients() {
        WebSocketServer server(19879);
        QVERIFY(server.start());

        QWebSocket client1, client2, client3;
        client1.open(QUrl("ws://localhost:19879"));
        client2.open(QUrl("ws://localhost:19879"));
        client3.open(QUrl("ws://localhost:19879"));

        QVERIFY(QTest::qWaitFor([&]() { return server.clientCount() >= 3; }, 3000));
        QCOMPARE(server.clientCount(), 3);

        client1.close();
        client2.close();
        client3.close();
        server.stop();
    }
};

QTEST_MAIN(TestWebSocketIntegration)
#include "test_websocket_integration.moc"
