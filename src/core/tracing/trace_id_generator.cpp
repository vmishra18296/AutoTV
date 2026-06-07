#include "trace_id_generator.h"

namespace AutoTV {

TraceIdGenerator& TraceIdGenerator::instance() {
    static TraceIdGenerator generator;
    return generator;
}

QString TraceIdGenerator::generateTraceId() {
    std::lock_guard<std::mutex> lock(m_mutex);
    // 128-bit trace ID = 32 hex characters
    auto* rng = QRandomGenerator::global();
    quint64 high = rng->generate64();
    quint64 low = rng->generate64();
    return QString("%1%2")
        .arg(high, 16, 16, QChar('0'))
        .arg(low, 16, 16, QChar('0'));
}

QString TraceIdGenerator::generateSpanId() {
    std::lock_guard<std::mutex> lock(m_mutex);
    // 64-bit span ID = 16 hex characters
    quint64 id = QRandomGenerator::global()->generate64();
    return QString("%1").arg(id, 16, 16, QChar('0'));
}

QString TraceIdGenerator::generateSessionId() {
    return QUuid::createUuid().toString(QUuid::WithoutBraces);
}

} // namespace AutoTV
