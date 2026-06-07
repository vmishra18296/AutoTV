#pragma once

#include <QString>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QByteArray>

namespace AutoTV {

class JsonSerializer {
public:
    [[nodiscard]] static QByteArray serialize(const QJsonObject& obj, bool compact = true) {
        QJsonDocument doc(obj);
        return doc.toJson(compact ? QJsonDocument::Compact : QJsonDocument::Indented);
    }

    [[nodiscard]] static QByteArray serialize(const QJsonArray& arr, bool compact = true) {
        QJsonDocument doc(arr);
        return doc.toJson(compact ? QJsonDocument::Compact : QJsonDocument::Indented);
    }

    [[nodiscard]] static QJsonObject deserializeObject(const QByteArray& data) {
        QJsonDocument doc = QJsonDocument::fromJson(data);
        return doc.object();
    }

    [[nodiscard]] static QJsonArray deserializeArray(const QByteArray& data) {
        QJsonDocument doc = QJsonDocument::fromJson(data);
        return doc.array();
    }

    [[nodiscard]] static bool isValid(const QByteArray& data) {
        QJsonParseError error;
        QJsonDocument::fromJson(data, &error);
        return error.error == QJsonParseError::NoError;
    }
};

} // namespace AutoTV
