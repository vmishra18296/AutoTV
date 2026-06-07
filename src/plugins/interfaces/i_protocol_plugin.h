#pragma once

#include <QString>
#include <QJsonObject>
#include <QJsonArray>
#include <memory>

namespace AutoTV {

/**
 * @brief Plugin interface for automotive protocol adapters
 * Enables scalable extension with new protocols (SOME/IP, CAN, AUTOSAR, etc.)
 */
class IProtocolPlugin {
public:
    virtual ~IProtocolPlugin() = default;

    /**
     * @brief Unique plugin identifier
     */
    [[nodiscard]] virtual QString pluginId() const = 0;

    /**
     * @brief Human-readable plugin name
     */
    [[nodiscard]] virtual QString pluginName() const = 0;

    /**
     * @brief Plugin version string
     */
    [[nodiscard]] virtual QString version() const = 0;

    /**
     * @brief Protocol type this plugin handles
     */
    [[nodiscard]] virtual QString protocolType() const = 0;

    /**
     * @brief Initialize the plugin with configuration
     */
    virtual bool initialize(const QJsonObject& config) = 0;

    /**
     * @brief Start monitoring/capturing
     */
    virtual bool start() = 0;

    /**
     * @brief Stop monitoring/capturing
     */
    virtual void stop() = 0;

    /**
     * @brief Check if plugin is currently active
     */
    [[nodiscard]] virtual bool isActive() const = 0;

    /**
     * @brief Parse protocol-specific payload into standard format
     */
    [[nodiscard]] virtual QJsonObject parsePayload(const QByteArray& rawData) = 0;

    /**
     * @brief Get plugin capabilities
     */
    [[nodiscard]] virtual QJsonObject capabilities() const = 0;

    /**
     * @brief Get plugin health/status info
     */
    [[nodiscard]] virtual QJsonObject status() const = 0;
};

/**
 * @brief Plugin factory for creating protocol plugin instances
 */
class IPluginFactory {
public:
    virtual ~IPluginFactory() = default;
    [[nodiscard]] virtual std::unique_ptr<IProtocolPlugin> create() = 0;
    [[nodiscard]] virtual QString pluginId() const = 0;
};

} // namespace AutoTV
