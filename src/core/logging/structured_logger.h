#pragma once

#include <QObject>
#include <QString>
#include <QJsonObject>
#include <QDateTime>
#include <QMutex>
#include <functional>
#include <vector>
#include <memory>

namespace AutoTV {

enum class LogLevel {
    Trace,
    Debug,
    Info,
    Warning,
    Error,
    Fatal
};

inline QString logLevelToString(LogLevel level) {
    switch (level) {
        case LogLevel::Trace: return "TRACE";
        case LogLevel::Debug: return "DEBUG";
        case LogLevel::Info: return "INFO";
        case LogLevel::Warning: return "WARN";
        case LogLevel::Error: return "ERROR";
        case LogLevel::Fatal: return "FATAL";
    }
    return "UNKNOWN";
}

/**
 * @brief Structured log entry in JSON format
 */
struct LogEntry {
    QDateTime timestamp;
    LogLevel level;
    QString message;
    QString traceId;
    QString spanId;
    QString service;
    QString layer;
    QJsonObject context;

    [[nodiscard]] QJsonObject toJson() const {
        QJsonObject obj;
        obj["timestamp"] = timestamp.toString(Qt::ISODateWithMs);
        obj["level"] = logLevelToString(level);
        obj["message"] = message;
        if (!traceId.isEmpty()) obj["traceId"] = traceId;
        if (!spanId.isEmpty()) obj["spanId"] = spanId;
        if (!service.isEmpty()) obj["service"] = service;
        if (!layer.isEmpty()) obj["layer"] = layer;
        if (!context.isEmpty()) obj["context"] = context;
        return obj;
    }
};

/**
 * @brief Log sink interface for extensible output
 */
class ILogSink {
public:
    virtual ~ILogSink() = default;
    virtual void write(const LogEntry& entry) = 0;
    virtual void flush() = 0;
};

/**
 * @brief Structured JSON logger with multiple sink support
 * Follows automotive-grade logging practices
 */
class StructuredLogger : public QObject {
    Q_OBJECT

public:
    static StructuredLogger& instance();

    void setMinLevel(LogLevel level) { m_minLevel = level; }
    void addSink(std::shared_ptr<ILogSink> sink);

    void log(LogLevel level, const QString& message,
             const QString& traceId = {},
             const QString& spanId = {},
             const QJsonObject& context = {});

    void trace(const QString& msg, const QJsonObject& ctx = {}) {
        log(LogLevel::Trace, msg, {}, {}, ctx);
    }
    void debug(const QString& msg, const QJsonObject& ctx = {}) {
        log(LogLevel::Debug, msg, {}, {}, ctx);
    }
    void info(const QString& msg, const QJsonObject& ctx = {}) {
        log(LogLevel::Info, msg, {}, {}, ctx);
    }
    void warn(const QString& msg, const QJsonObject& ctx = {}) {
        log(LogLevel::Warning, msg, {}, {}, ctx);
    }
    void error(const QString& msg, const QJsonObject& ctx = {}) {
        log(LogLevel::Error, msg, {}, {}, ctx);
    }
    void fatal(const QString& msg, const QJsonObject& ctx = {}) {
        log(LogLevel::Fatal, msg, {}, {}, ctx);
    }

    void setServiceName(const QString& name) { m_serviceName = name; }
    void setLayerName(const QString& layer) { m_layerName = layer; }

signals:
    void logEmitted(const LogEntry& entry);

private:
    StructuredLogger() = default;
    LogLevel m_minLevel{LogLevel::Info};
    QString m_serviceName;
    QString m_layerName;
    std::vector<std::shared_ptr<ILogSink>> m_sinks;
    QMutex m_mutex;
};

} // namespace AutoTV
