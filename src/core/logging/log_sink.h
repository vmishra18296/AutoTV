#pragma once

#include "structured_logger.h"
#include <QFile>
#include <QTextStream>
#include <QJsonDocument>

namespace AutoTV {

/**
 * @brief Console log sink - outputs structured JSON to stdout
 */
class ConsoleLogSink : public ILogSink {
public:
    void write(const LogEntry& entry) override {
        QJsonDocument doc(entry.toJson());
        fprintf(stdout, "%s\n", doc.toJson(QJsonDocument::Compact).constData());
    }
    void flush() override { fflush(stdout); }
};

/**
 * @brief File log sink - writes structured JSON to a file
 */
class FileLogSink : public ILogSink {
public:
    explicit FileLogSink(const QString& filePath)
        : m_file(filePath) {
        m_file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text);
    }
    ~FileLogSink() override { m_file.close(); }

    void write(const LogEntry& entry) override {
        if (m_file.isOpen()) {
            QJsonDocument doc(entry.toJson());
            m_file.write(doc.toJson(QJsonDocument::Compact));
            m_file.write("\n");
        }
    }
    void flush() override { m_file.flush(); }

private:
    QFile m_file;
};

/**
 * @brief WebSocket log sink - forwards logs to connected WebSocket clients
 */
class WebSocketLogSink : public ILogSink {
public:
    using EmitFunc = std::function<void(const QJsonObject&)>;

    explicit WebSocketLogSink(EmitFunc emitter)
        : m_emitter(std::move(emitter)) {}

    void write(const LogEntry& entry) override {
        if (m_emitter) {
            m_emitter(entry.toJson());
        }
    }
    void flush() override {}

private:
    EmitFunc m_emitter;
};

} // namespace AutoTV
