#pragma once

#include <QString>
#include <QDateTime>
#include <chrono>

namespace AutoTV {

class TimestampUtils {
public:
    [[nodiscard]] static QDateTime now() {
        return QDateTime::currentDateTimeUtc();
    }

    [[nodiscard]] static qint64 nowEpochMs() {
        return QDateTime::currentMSecsSinceEpoch();
    }

    [[nodiscard]] static QString toIso8601(const QDateTime& dt) {
        return dt.toString(Qt::ISODateWithMs);
    }

    [[nodiscard]] static QDateTime fromIso8601(const QString& str) {
        return QDateTime::fromString(str, Qt::ISODateWithMs);
    }

    [[nodiscard]] static qint64 durationMs(const QDateTime& start, const QDateTime& end) {
        return start.msecsTo(end);
    }
};

} // namespace AutoTV
