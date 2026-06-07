#include <QtTest>
#include "plugins/someip/someip_plugin.h"

using namespace AutoTV;

class TestSomeIpPlugin : public QObject {
    Q_OBJECT

private slots:
    void testPluginMetadata() {
        SomeIpPlugin plugin;
        QCOMPARE(plugin.pluginId(), "someip-v1");
        QCOMPARE(plugin.pluginName(), "SOME/IP Protocol Monitor");
        QCOMPARE(plugin.protocolType(), "SOME/IP");
    }

    void testInitializeAndStart() {
        SomeIpPlugin plugin;
        QVERIFY(!plugin.isActive());

        QJsonObject config;
        config["interface"] = "eth0";
        QVERIFY(plugin.initialize(config));
        QVERIFY(plugin.start());
        QVERIFY(plugin.isActive());

        plugin.stop();
        QVERIFY(!plugin.isActive());
    }

    void testParseValidSomeIpPayload() {
        SomeIpPlugin plugin;
        plugin.initialize({});
        plugin.start();

        // Construct a minimal SOME/IP header (16 bytes)
        // Message ID: Service=0x1234, Method=0x0001
        // Length: 8 (just header continuation)
        // Request ID: Client=0xABCD, Session=0x0001
        // Protocol version: 1, Interface version: 1
        // Message type: 0x00 (REQUEST)
        // Return code: 0x00 (E_OK)
        QByteArray data;
        QDataStream stream(&data, QIODevice::WriteOnly);
        stream.setByteOrder(QDataStream::BigEndian);
        stream << quint32(0x12340001); // messageId
        stream << quint32(8);          // length
        stream << quint32(0xABCD0001); // requestId
        stream << quint8(1);           // protocolVersion
        stream << quint8(1);           // interfaceVersion
        stream << quint8(0x00);        // messageType (REQUEST)
        stream << quint8(0x00);        // returnCode (E_OK)

        auto result = plugin.parsePayload(data);

        QCOMPARE(result["serviceId"].toInt(), 0x1234);
        QCOMPARE(result["methodId"].toInt(), 0x0001);
        QCOMPARE(result["clientId"].toInt(), 0xABCD);
        QCOMPARE(result["messageType"].toString(), "REQUEST");
        QCOMPARE(result["returnCode"].toInt(), 0);
    }

    void testParseTooShortPayload() {
        SomeIpPlugin plugin;
        plugin.initialize({});

        QByteArray shortData(4, '\0'); // Too short for SOME/IP header
        auto result = plugin.parsePayload(shortData);
        QVERIFY(result.contains("error"));
    }

    void testCapabilities() {
        SomeIpPlugin plugin;
        auto caps = plugin.capabilities();
        QVERIFY(caps["parsePayload"].toBool());
        QVERIFY(caps["realTimeMonitoring"].toBool());
    }

    void testPluginFactory() {
        SomeIpPluginFactory factory;
        QCOMPARE(factory.pluginId(), "someip-v1");

        auto plugin = factory.create();
        QVERIFY(plugin != nullptr);
        QCOMPARE(plugin->pluginId(), "someip-v1");
    }
};

QTEST_MAIN(TestSomeIpPlugin)
#include "test_someip_plugin.moc"
