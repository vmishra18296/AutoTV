#pragma once
#include <QObject>
#include <QQmlEngine>
#include <QJsonArray>
#include "../services/export/export_service.h"

namespace AutoTV {

class ExportController : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Created in C++")

public:
    explicit ExportController(ExportService* service, QObject* parent = nullptr);

    Q_INVOKABLE bool exportData(const QJsonArray& data, const QString& path, const QString& format);
    Q_INVOKABLE QStringList formats() const;

signals:
    void exportDone(const QString& path);
    void exportError(const QString& error);

private:
    ExportService* m_service;
};

} // namespace AutoTV
