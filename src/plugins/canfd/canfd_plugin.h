#pragma once
#include "../interfaces/i_protocol_plugin.h"

namespace AutoTV {

/**
 * @brief CAN/CAN FD protocol plugin
 * Monitors and parses CAN (Controller Area Network) frames
 */
class CanFdPlugin : public IProtocolPlugin {
public:
    [[nodiscard]] QString pluginId() const override { return "canfd-v1"; }
    [[nodiscard]] QString pluginName() const override { return "CAN/CAN FD Protocol Monitor"; }
    [[nodiscard]] QString version() const override { return "1.0.0"; }
    [[nodiscard]] QString protocolType() const override { return "CAN/CAN FD"; }

    bool initialize(const QJsonObject& config) override { m_config = config; return true; }
    bool start() override { m_active = true; return true; }
    void stop() override { m_active = false; }
    [[nodiscard]] bool isActive() const override { return m_active; }

    [[nodiscard]] QJsonObject parsePayload(const QByteArray& rawData) override {
        QJsonObject result;
        if (rawData.size() < 4) {
            result["error"] = "Insufficient CAN frame data";
            return result;
        }

        // Parse CAN frame: ID (4 bytes) + DLC (1 byte) + Data (0-64 bytes for CAN FD)
        quint32 canId = 0;
        memcpy(&canId, rawData.constData(), 4);

        result["canId"] = QString("0x%1").arg(canId & 0x1FFFFFFF, 8, 16, QChar('0'));
        result["isExtended"] = (canId & 0x80000000) != 0;
        result["isRemote"] = (canId & 0x40000000) != 0;
        result["isFD"] = rawData.size() > 12; // CAN FD supports >8 bytes payload

        if (rawData.size() > 4) {
            int dlc = static_cast<unsigned char>(rawData[4]);
            result["dlc"] = dlc;
            result["payloadSize"] = rawData.size() - 5;

            QString hexData;
            for (int i = 5; i < rawData.size(); ++i) {
                hexData += QString("%1 ").arg(static_cast<unsigned char>(rawData[i]), 2, 16, QChar('0'));
            }
            result["data"] = hexData.trimmed();
        }

        m_framesParsed++;
        return result;
    }

    [[nodiscard]] QJsonObject capabilities() const override {
        return QJsonObject{
            {"parsePayload", true},
            {"canClassic", true},
            {"canFD", true},
            {"maxPayload", 64},
            {"baudRates", "125k, 250k, 500k, 1M, 2M, 5M"}
        };
    }

    [[nodiscard]] QJsonObject status() const override {
        return QJsonObject{
            {"active", m_active},
            {"framesParsed", m_framesParsed}
        };
    }

private:
    bool m_active{false};
    QJsonObject m_config;
    int m_framesParsed{0};
};

class CanFdPluginFactory : public IPluginFactory {
public:
    std::unique_ptr<IProtocolPlugin> create() override {
        return std::make_unique<CanFdPlugin>();
    }
    QString pluginId() const override { return "canfd-v1"; }
};

} // namespace AutoTV
