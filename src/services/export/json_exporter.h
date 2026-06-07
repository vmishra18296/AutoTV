#pragma once
#include "export_service.h"
#include <QFile>
#include <QJsonDocument>

namespace AutoTV {

class JsonExporter : public IExporter {
public:
    bool exportData(const QJsonArray& data, const QString& filePath) override {
        QFile file(filePath);
        if (!file.open(QIODevice::WriteOnly)) {
            return false;
        }

        QJsonDocument doc(data);
        file.write(doc.toJson(QJsonDocument::Indented));
        file.close();
        return true;
    }

    QString fileExtension() const override { return "json"; }
};

} // namespace AutoTV
