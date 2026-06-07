#include "someip_plugin.h"
#include <QDataStream>

namespace AutoTV {

bool SomeIpPlugin::initialize(const QJsonObject& config) {
    m_config = config;
    return true;
}

bool SomeIpPlugin::start() {
    m_active = true;
    m_messagesParsed = 0;
    return true;
}

void SomeIpPlugin::stop() {
    m_active = false;
}

QJsonObject SomeIpPlugin::parsePayload(const QByteArray& rawData) {
    QJsonObject result;

    if (rawData.size() < 16) {
        result["error"] = "Insufficient data for SOME/IP header (need 16 bytes)";
        return result;
    }

    auto header = parseSomeIpHeader(rawData);

    result["messageId"] = static_cast<qint64>(header.messageId);
    result["serviceId"] = static_cast<int>((header.messageId >> 16) & 0xFFFF);
    result["methodId"] = static_cast<int>(header.messageId & 0xFFFF);
    result["length"] = static_cast<qint64>(header.length);
    result["requestId"] = static_cast<qint64>(header.requestId);
    result["clientId"] = static_cast<int>((header.requestId >> 16) & 0xFFFF);
    result["sessionId"] = static_cast<int>(header.requestId & 0xFFFF);
    result["protocolVersion"] = header.protocolVersion;
    result["interfaceVersion"] = header.interfaceVersion;

    QString msgType;
    switch (header.messageType) {
        case 0x00: msgType = "REQUEST"; break;
        case 0x01: msgType = "REQUEST_NO_RETURN"; break;
        case 0x02: msgType = "NOTIFICATION"; break;
        case 0x80: msgType = "RESPONSE"; break;
        case 0x81: msgType = "ERROR"; break;
        default: msgType = QString("UNKNOWN(0x%1)").arg(header.messageType, 2, 16, QChar('0'));
    }
    result["messageType"] = msgType;

    result["returnCode"] = static_cast<int>(header.returnCode);
    result["payloadSize"] = rawData.size() - 16;

    m_messagesParsed++;
    return result;
}

QJsonObject SomeIpPlugin::capabilities() const {
    QJsonObject caps;
    caps["parsePayload"] = true;
    caps["realTimeMonitoring"] = true;
    caps["serviceDiscovery"] = true;
    caps["eventSubscription"] = true;
    caps["supportedVersions"] = "SOME/IP 1.0";
    return caps;
}

QJsonObject SomeIpPlugin::status() const {
    QJsonObject s;
    s["active"] = m_active;
    s["messagesParsed"] = m_messagesParsed;
    s["pluginId"] = pluginId();
    return s;
}

SomeIpPlugin::SomeIpHeader SomeIpPlugin::parseSomeIpHeader(const QByteArray& data) {
    SomeIpHeader header{};
    QDataStream stream(data);
    stream.setByteOrder(QDataStream::BigEndian);
    stream >> header.messageId;
    stream >> header.length;
    stream >> header.requestId;
    stream >> header.protocolVersion;
    stream >> header.interfaceVersion;
    stream >> header.messageType;
    stream >> header.returnCode;
    return header;
}

} // namespace AutoTV
