#pragma once

#include "../interfaces/i_protocol_plugin.h"

namespace AutoTV {

/**
 * @brief SOME/IP protocol plugin
 * Monitors and parses SOME/IP (Scalable service-Oriented MiddlewarE over IP) messages
 */
class SomeIpPlugin : public IProtocolPlugin {
public:
    SomeIpPlugin() = default;

    [[nodiscard]] QString pluginId() const override { return "someip-v1"; }
    [[nodiscard]] QString pluginName() const override { return "SOME/IP Protocol Monitor"; }
    [[nodiscard]] QString version() const override { return "1.0.0"; }
    [[nodiscard]] QString protocolType() const override { return "SOME/IP"; }

    bool initialize(const QJsonObject& config) override;
    bool start() override;
    void stop() override;
    [[nodiscard]] bool isActive() const override { return m_active; }

    [[nodiscard]] QJsonObject parsePayload(const QByteArray& rawData) override;
    [[nodiscard]] QJsonObject capabilities() const override;
    [[nodiscard]] QJsonObject status() const override;

private:
    bool m_active{false};
    QJsonObject m_config;
    int m_messagesParsed{0};

    struct SomeIpHeader {
        quint32 messageId;
        quint32 length;
        quint32 requestId;
        quint8 protocolVersion;
        quint8 interfaceVersion;
        quint8 messageType;
        quint8 returnCode;
    };

    SomeIpHeader parseSomeIpHeader(const QByteArray& data);
};

class SomeIpPluginFactory : public IPluginFactory {
public:
    std::unique_ptr<IProtocolPlugin> create() override {
        return std::make_unique<SomeIpPlugin>();
    }
    QString pluginId() const override { return "someip-v1"; }
};

} // namespace AutoTV
