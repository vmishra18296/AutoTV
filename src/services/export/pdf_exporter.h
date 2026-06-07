#pragma once
#include "export_service.h"
#include <QFile>
#include <QTextStream>
#include <QJsonDocument>

namespace AutoTV {

/**
 * @brief PDF exporter - generates a text-based report (simplified PDF substitute)
 * In production, integrate with a library like libharu or QPrinter
 */
class PdfExporter : public IExporter {
public:
    bool exportData(const QJsonArray& data, const QString& filePath) override {
        // Simplified: Generate HTML that can be printed to PDF via QPrinter
        QFile file(filePath.endsWith(".html") ? filePath : filePath + ".html");
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            return false;
        }

        QTextStream stream(&file);
        stream << "<!DOCTYPE html>\n<html><head>\n";
        stream << "<title>AutoTV Export Report</title>\n";
        stream << "<style>\n";
        stream << "body { font-family: 'Segoe UI', Arial, sans-serif; margin: 40px; }\n";
        stream << "table { border-collapse: collapse; width: 100%; }\n";
        stream << "th, td { border: 1px solid #ddd; padding: 8px; text-align: left; }\n";
        stream << "th { background-color: #1a237e; color: white; }\n";
        stream << "tr:nth-child(even) { background-color: #f2f2f2; }\n";
        stream << ".header { color: #1a237e; border-bottom: 2px solid #1a237e; }\n";
        stream << "</style></head><body>\n";
        stream << "<h1 class='header'>AutoTV - Automotive Observability Report</h1>\n";
        stream << "<p>Generated: " << QDateTime::currentDateTimeUtc().toString(Qt::ISODate) << "</p>\n";
        stream << "<p>Records: " << data.size() << "</p>\n";

        if (!data.isEmpty()) {
            stream << "<table>\n<tr>\n";
            QJsonObject first = data[0].toObject();
            QStringList keys = first.keys();

            for (const auto& key : keys) {
                stream << "<th>" << key << "</th>\n";
            }
            stream << "</tr>\n";

            for (const auto& item : data) {
                stream << "<tr>\n";
                QJsonObject obj = item.toObject();
                for (const auto& key : keys) {
                    stream << "<td>" << obj[key].toVariant().toString() << "</td>\n";
                }
                stream << "</tr>\n";
            }
            stream << "</table>\n";
        }

        stream << "</body></html>\n";
        file.close();
        return true;
    }

    QString fileExtension() const override { return "pdf"; }
};

} // namespace AutoTV
