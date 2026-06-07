#include "structured_logger.h"
#include <QJsonDocument>
#include <QDebug>

namespace AutoTV {

StructuredLogger& StructuredLogger::instance() {
    static StructuredLogger logger;
    return logger;
}

void StructuredLogger::addSink(std::shared_ptr<ILogSink> sink) {
    QMutexLocker locker(&m_mutex);
    m_sinks.push_back(std::move(sink));
}

void StructuredLogger::log(LogLevel level, const QString& message,
                           const QString& traceId, const QString& spanId,
                           const QJsonObject& context) {
    if (level < m_minLevel) {
        return;
    }

    LogEntry entry;
    entry.timestamp = QDateTime::currentDateTimeUtc();
    entry.level = level;
    entry.message = message;
    entry.traceId = traceId;
    entry.spanId = spanId;
    entry.service = m_serviceName;
    entry.layer = m_layerName;
    entry.context = context;

    {
        QMutexLocker locker(&m_mutex);
        for (auto& sink : m_sinks) {
            sink->write(entry);
        }
    }

    emit logEmitted(entry);
}

} // namespace AutoTV
