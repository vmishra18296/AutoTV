#pragma once

#include <QObject>
#include <QJsonObject>
#include <QJsonArray>
#include <QString>

namespace AutoTV {

/**
 * @brief Payload diff result
 */
struct PayloadDiff {
    QString path;
    QString type; // "added", "removed", "modified"
    QJsonValue oldValue;
    QJsonValue newValue;
};

/**
 * @brief Payload comparison engine
 * Compares request/response payloads between spans or trace versions
 */
class PayloadDiffEngine : public QObject {
    Q_OBJECT

public:
    explicit PayloadDiffEngine(QObject* parent = nullptr);

    /**
     * @brief Compare two JSON payloads
     * @return Array of differences
     */
    Q_INVOKABLE QJsonArray comparePayloads(const QJsonObject& payload1,
                                            const QJsonObject& payload2);

    /**
     * @brief Compare request/response within a span
     */
    Q_INVOKABLE QJsonArray compareSpanPayloads(const QJsonObject& spanData);

    /**
     * @brief Compare the same layer's payload across two traces
     */
    Q_INVOKABLE QJsonArray compareAcrossTraces(const QJsonObject& span1,
                                               const QJsonObject& span2);

    /**
     * @brief Get payload transformation summary across layers
     */
    Q_INVOKABLE QJsonObject getTransformationSummary(const QJsonArray& spans);

private:
    void diffObjects(const QJsonObject& obj1, const QJsonObject& obj2,
                     const QString& path, QJsonArray& diffs);
    void diffArrays(const QJsonArray& arr1, const QJsonArray& arr2,
                    const QString& path, QJsonArray& diffs);
    void addDiff(QJsonArray& diffs, const QString& path, const QString& type,
                 const QJsonValue& oldVal, const QJsonValue& newVal);
};

} // namespace AutoTV
