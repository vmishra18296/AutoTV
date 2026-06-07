#pragma once
#include "export_service.h"
#include <QFile>
#include <QTextStream>

namespace AutoTV {

class CsvExporter : public IExporter {
public:
    bool exportData(const QJsonArray& data, const QString& filePath) override {
        QFile file(filePath);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            return false;
        }

        QTextStream stream(&file);

        if (data.isEmpty()) {
            return true;
        }

        // Write header from first object keys
        QJsonObject first = data[0].toObject();
        QStringList keys = first.keys();
        stream << keys.join(",") << "\n";

        // Write data rows
        for (const auto& item : data) {
            QJsonObject obj = item.toObject();
            QStringList values;
            for (const auto& key : keys) {
                QString val = obj[key].toVariant().toString();
                // Escape CSV special characters
                if (val.contains(',') || val.contains('"') || val.contains('\n')) {
                    val = "\"" + val.replace("\"", "\"\"") + "\"";
                }
                values.append(val);
            }
            stream << values.join(",") << "\n";
        }

        file.close();
        return true;
    }

    QString fileExtension() const override { return "csv"; }
};

} // namespace AutoTV
