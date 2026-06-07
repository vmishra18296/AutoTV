#include <QtTest>
#include "services/payload_diff/payload_diff_engine.h"

using namespace AutoTV;

class TestPayloadDiff : public QObject {
    Q_OBJECT

private slots:
    void testIdenticalPayloads() {
        PayloadDiffEngine engine;
        QJsonObject payload;
        payload["key"] = "value";
        payload["number"] = 42;

        auto diffs = engine.comparePayloads(payload, payload);
        QCOMPARE(diffs.size(), 0);
    }

    void testAddedField() {
        PayloadDiffEngine engine;
        QJsonObject p1; p1["name"] = "test";
        QJsonObject p2; p2["name"] = "test"; p2["added"] = "new";

        auto diffs = engine.comparePayloads(p1, p2);
        QCOMPARE(diffs.size(), 1);
        QCOMPARE(diffs[0].toObject()["type"].toString(), "added");
        QCOMPARE(diffs[0].toObject()["path"].toString(), "$.added");
    }

    void testRemovedField() {
        PayloadDiffEngine engine;
        QJsonObject p1; p1["name"] = "test"; p1["removed"] = "old";
        QJsonObject p2; p2["name"] = "test";

        auto diffs = engine.comparePayloads(p1, p2);
        QCOMPARE(diffs.size(), 1);
        QCOMPARE(diffs[0].toObject()["type"].toString(), "removed");
    }

    void testModifiedField() {
        PayloadDiffEngine engine;
        QJsonObject p1; p1["speed"] = 100;
        QJsonObject p2; p2["speed"] = 120;

        auto diffs = engine.comparePayloads(p1, p2);
        QCOMPARE(diffs.size(), 1);
        QCOMPARE(diffs[0].toObject()["type"].toString(), "modified");
        QCOMPARE(diffs[0].toObject()["oldValue"].toInt(), 100);
        QCOMPARE(diffs[0].toObject()["newValue"].toInt(), 120);
    }

    void testNestedObjectDiff() {
        PayloadDiffEngine engine;
        QJsonObject inner1; inner1["x"] = 1;
        QJsonObject inner2; inner2["x"] = 2;

        QJsonObject p1; p1["nested"] = inner1;
        QJsonObject p2; p2["nested"] = inner2;

        auto diffs = engine.comparePayloads(p1, p2);
        QCOMPARE(diffs.size(), 1);
        QVERIFY(diffs[0].toObject()["path"].toString().contains("nested"));
    }

    void testArrayDiff() {
        PayloadDiffEngine engine;
        QJsonArray arr1; arr1.append(1); arr1.append(2);
        QJsonArray arr2; arr1.append(1); arr2.append(2); arr2.append(3);

        QJsonObject p1; p1["items"] = arr1;
        QJsonObject p2; p2["items"] = arr2;

        auto diffs = engine.comparePayloads(p1, p2);
        QVERIFY(diffs.size() > 0);
    }

    void testCompareSpanPayloads() {
        PayloadDiffEngine engine;
        QJsonObject span;
        QJsonObject req; req["command"] = "setSpeed";
        QJsonObject res; res["command"] = "setSpeed"; res["result"] = "ok";

        span["requestPayload"] = req;
        span["responsePayload"] = res;

        auto diffs = engine.compareSpanPayloads(span);
        QVERIFY(diffs.size() > 0);
    }

    void testTransformationSummary() {
        PayloadDiffEngine engine;
        QJsonArray spans;

        QJsonObject span1;
        QJsonObject resp1; resp1["speed"] = 120;
        span1["layer"] = "Mobile App";
        span1["responsePayload"] = resp1;

        QJsonObject span2;
        QJsonObject req2; req2["speed"] = 120; req2["unit"] = "kmh";
        span2["layer"] = "API Layer";
        span2["requestPayload"] = req2;
        span2["responsePayload"] = req2;

        spans.append(span1);
        spans.append(span2);

        auto summary = engine.getTransformationSummary(spans);
        QVERIFY(summary.contains("transformations"));
    }
};

QTEST_MAIN(TestPayloadDiff)
#include "test_payload_diff.moc"
