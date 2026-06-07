#include "export_controller.h"

namespace AutoTV {

ExportController::ExportController(ExportService* service, QObject* parent)
    : QObject(parent), m_service(service) {
    connect(m_service, &ExportService::exportCompleted, this, &ExportController::exportDone);
    connect(m_service, &ExportService::exportFailed, this, &ExportController::exportError);
}

bool ExportController::exportData(const QJsonArray& data, const QString& path,
                                   const QString& format) {
    return m_service->exportTraces(data, path, format);
}

QStringList ExportController::formats() const {
    return m_service->supportedFormats();
}

} // namespace AutoTV
