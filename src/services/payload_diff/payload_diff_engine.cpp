#include "payload_diff_engine.h"

namespace AutoTV {

PayloadDiffEngine::PayloadDiffEngine(QObject* parent)
    : QObject(parent) {}

QJsonArray PayloadDiffEngine::comparePayloads(const QJsonObject& payload1,
                                              const QJsonObject& payload2) {
    QJsonArray diffs;
    diffObjects(payload1, payload2, "$", diffs);
    return diffs;
}

QJsonArray PayloadDiffEngine::compareSpanPayloads(const QJsonObject& spanData) {
    QJsonObject request = spanData["requestPayload"].toObject();
    QJsonObject response = spanData["responsePayload"].toObject();
    return comparePayloads(request, response);
}

QJsonArray PayloadDiffEngine::compareAcrossTraces(const QJsonObject& span1,
                                                   const QJsonObject& span2) {
    QJsonArray diffs;

    // Compare request payloads
    QJsonArray reqDiffs = comparePayloads(
        span1["requestPayload"].toObject(),
        span2["requestPayload"].toObject());

    for (const auto& d : reqDiffs) {
        QJsonObject diff = d.toObject();
        diff["scope"] = "request";
        diffs.append(diff);
    }

    // Compare response payloads
    QJsonArray resDiffs = comparePayloads(
        span1["responsePayload"].toObject(),
        span2["responsePayload"].toObject());

    for (const auto& d : resDiffs) {
        QJsonObject diff = d.toObject();
        diff["scope"] = "response";
        diffs.append(diff);
    }

    return diffs;
}

QJsonObject PayloadDiffEngine::getTransformationSummary(const QJsonArray& spans) {
    QJsonObject summary;
    QJsonArray transformations;

    for (int i = 0; i < spans.size() - 1; ++i) {
        QJsonObject currentSpan = spans[i].toObject();
        QJsonObject nextSpan = spans[i + 1].toObject();

        QJsonArray diffs = comparePayloads(
            currentSpan["responsePayload"].toObject(),
            nextSpan["requestPayload"].toObject());

        QJsonObject transform;
        transform["fromLayer"] = currentSpan["layer"];
        transform["toLayer"] = nextSpan["layer"];
        transform["changeCount"] = diffs.size();
        transform["changes"] = diffs;
        transformations.append(transform);
    }

    summary["transformations"] = transformations;
    summary["totalLayers"] = spans.size();
    return summary;
}

void PayloadDiffEngine::diffObjects(const QJsonObject& obj1, const QJsonObject& obj2,
                                     const QString& path, QJsonArray& diffs) {
    // Check for removed/modified keys
    for (auto it = obj1.begin(); it != obj1.end(); ++it) {
        QString currentPath = path + "." + it.key();

        if (!obj2.contains(it.key())) {
            addDiff(diffs, currentPath, "removed", it.value(), QJsonValue::Undefined);
        } else {
            QJsonValue val1 = it.value();
            QJsonValue val2 = obj2[it.key()];

            if (val1.type() != val2.type()) {
                addDiff(diffs, currentPath, "modified", val1, val2);
            } else if (val1.isObject() && val2.isObject()) {
                diffObjects(val1.toObject(), val2.toObject(), currentPath, diffs);
            } else if (val1.isArray() && val2.isArray()) {
                diffArrays(val1.toArray(), val2.toArray(), currentPath, diffs);
            } else if (val1 != val2) {
                addDiff(diffs, currentPath, "modified", val1, val2);
            }
        }
    }

    // Check for added keys
    for (auto it = obj2.begin(); it != obj2.end(); ++it) {
        if (!obj1.contains(it.key())) {
            QString currentPath = path + "." + it.key();
            addDiff(diffs, currentPath, "added", QJsonValue::Undefined, it.value());
        }
    }
}

void PayloadDiffEngine::diffArrays(const QJsonArray& arr1, const QJsonArray& arr2,
                                    const QString& path, QJsonArray& diffs) {
    int maxSize = std::max(arr1.size(), arr2.size());

    for (int i = 0; i < maxSize; ++i) {
        QString currentPath = QString("%1[%2]").arg(path).arg(i);

        if (i >= arr1.size()) {
            addDiff(diffs, currentPath, "added", QJsonValue::Undefined, arr2[i]);
        } else if (i >= arr2.size()) {
            addDiff(diffs, currentPath, "removed", arr1[i], QJsonValue::Undefined);
        } else if (arr1[i] != arr2[i]) {
            if (arr1[i].isObject() && arr2[i].isObject()) {
                diffObjects(arr1[i].toObject(), arr2[i].toObject(), currentPath, diffs);
            } else {
                addDiff(diffs, currentPath, "modified", arr1[i], arr2[i]);
            }
        }
    }
}

void PayloadDiffEngine::addDiff(QJsonArray& diffs, const QString& path,
                                 const QString& type, const QJsonValue& oldVal,
                                 const QJsonValue& newVal) {
    QJsonObject diff;
    diff["path"] = path;
    diff["type"] = type;
    if (!oldVal.isUndefined()) diff["oldValue"] = oldVal;
    if (!newVal.isUndefined()) diff["newValue"] = newVal;
    diffs.append(diff);
}

} // namespace AutoTV
