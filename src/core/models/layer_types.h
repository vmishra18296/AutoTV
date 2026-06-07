#pragma once

#include <QString>
#include <QDateTime>
#include <QJsonObject>
#include <QJsonArray>
#include <QVariantMap>
#include <vector>
#include <optional>

namespace AutoTV {

/**
 * @brief Defines the automotive communication layers
 * from IVI to Instrument Cluster
 */
enum class LayerType {
    MobileApp,
    ApiLayer,
    Middleware,
    VehicleHAL,
    SOMEIP,
    GatewayECU,
    CAN_CANFD,
    InstrumentCluster
};

enum class EventStatus {
    Success,
    Failure,
    Timeout,
    Crash,
    Retry
};

inline QString layerTypeToString(LayerType layer) {
    switch (layer) {
        case LayerType::MobileApp: return QStringLiteral("Mobile App");
        case LayerType::ApiLayer: return QStringLiteral("API Layer");
        case LayerType::Middleware: return QStringLiteral("Middleware");
        case LayerType::VehicleHAL: return QStringLiteral("Vehicle HAL");
        case LayerType::SOMEIP: return QStringLiteral("SOME/IP");
        case LayerType::GatewayECU: return QStringLiteral("Gateway ECU");
        case LayerType::CAN_CANFD: return QStringLiteral("CAN/CAN FD");
        case LayerType::InstrumentCluster: return QStringLiteral("Instrument Cluster");
    }
    return QStringLiteral("Unknown");
}

inline LayerType stringToLayerType(const QString& str) {
    if (str == "Mobile App") return LayerType::MobileApp;
    if (str == "API Layer") return LayerType::ApiLayer;
    if (str == "Middleware") return LayerType::Middleware;
    if (str == "Vehicle HAL") return LayerType::VehicleHAL;
    if (str == "SOME/IP") return LayerType::SOMEIP;
    if (str == "Gateway ECU") return LayerType::GatewayECU;
    if (str == "CAN/CAN FD") return LayerType::CAN_CANFD;
    if (str == "Instrument Cluster") return LayerType::InstrumentCluster;
    return LayerType::MobileApp;
}

inline QString eventStatusToString(EventStatus status) {
    switch (status) {
        case EventStatus::Success: return QStringLiteral("success");
        case EventStatus::Failure: return QStringLiteral("failure");
        case EventStatus::Timeout: return QStringLiteral("timeout");
        case EventStatus::Crash: return QStringLiteral("crash");
        case EventStatus::Retry: return QStringLiteral("retry");
    }
    return QStringLiteral("unknown");
}

inline EventStatus stringToEventStatus(const QString& str) {
    if (str == "success") return EventStatus::Success;
    if (str == "failure") return EventStatus::Failure;
    if (str == "timeout") return EventStatus::Timeout;
    if (str == "crash") return EventStatus::Crash;
    if (str == "retry") return EventStatus::Retry;
    return EventStatus::Failure;
}

} // namespace AutoTV
