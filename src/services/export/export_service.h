#pragma once

#include <QObject>
#include <QString>
#include <QJsonArray>
#include <QJsonObject>

namespace AutoTV {

enum class ExportFormat { CSV, JSON, PDF };

class IExporter {
public:
    virtual ~IExporter() = default;
    virtual bool exportData(const QJsonArray& data, const QString& filePath) = 0;
    virtual QString fileExtension() const = 0;
};

/**
 * @brief Export service - manages data export in multiple formats
 */
class ExportService : public QObject {
    Q_OBJECT

public:
    explicit ExportService(QObject* parent = nullptr);

    Q_INVOKABLE bool exportTraces(const QJsonArray& traces, const QString& filePath,
                                   const QString& format);
    Q_INVOKABLE bool exportCrashes(const QJsonArray& crashes, const QString& filePath,
                                    const QString& format);
    Q_INVOKABLE bool exportMetrics(const QJsonArray& metrics, const QString& filePath,
                                    const QString& format);

    Q_INVOKABLE QStringList supportedFormats() const;

signals:
    void exportCompleted(const QString& filePath);
    void exportFailed(const QString& error);
};

} // namespace AutoTV
