#pragma once

#include <QString>
#include <QUuid>

namespace AutoTV {

class UuidGenerator {
public:
    [[nodiscard]] static QString generate() {
        return QUuid::createUuid().toString(QUuid::WithoutBraces);
    }
};

} // namespace AutoTV
