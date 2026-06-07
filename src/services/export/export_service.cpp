#include "export_service.h"
#include "csv_exporter.h"
#include "json_exporter.h"
#include "pdf_exporter.h"

namespace AutoTV {

ExportService::ExportService(QObject* parent)
    : QObject(parent) {}

bool ExportService::exportTraces(const QJsonArray& traces, const QString& filePath,
                                  const QString& format) {
    std::unique_ptr<IExporter> exporter;

    if (format == "csv") {
        exporter = std::make_unique<CsvExporter>();
    } else if (format == "json") {
        exporter = std::make_unique<JsonExporter>();
    } else if (format == "pdf") {
        exporter = std::make_unique<PdfExporter>();
    } else {
        emit exportFailed("Unsupported format: " + format);
        return false;
    }

    bool success = exporter->exportData(traces, filePath);
    if (success) {
        emit exportCompleted(filePath);
    } else {
        emit exportFailed("Export failed for: " + filePath);
    }
    return success;
}

bool ExportService::exportCrashes(const QJsonArray& crashes, const QString& filePath,
                                   const QString& format) {
    return exportTraces(crashes, filePath, format); // Same logic
}

bool ExportService::exportMetrics(const QJsonArray& metrics, const QString& filePath,
                                   const QString& format) {
    return exportTraces(metrics, filePath, format); // Same logic
}

QStringList ExportService::supportedFormats() const {
    return {"csv", "json", "pdf"};
}

} // namespace AutoTV
