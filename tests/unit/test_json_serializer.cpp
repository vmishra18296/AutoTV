#include <QtTest>
#include "core/utils/json_serializer.h"

using namespace AutoTV;

class TestJsonSerializer : public QObject {
    Q_OBJECT

private slots:
    void testSerializeObject() {
        QJsonObject obj;
        obj["key"] = "value";
        obj["number"] = 42;

        auto bytes = JsonSerializer::serialize(obj);
        QVERIFY(!bytes.isEmpty());
        QVERIFY(bytes.contains("key"));
    }

    void testDeserializeObject() {
        QByteArray data = R"({"name":"AutoTV","version":1})";
        auto obj = JsonSerializer::deserializeObject(data);
        QCOMPARE(obj["name"].toString(), "AutoTV");
        QCOMPARE(obj["version"].toInt(), 1);
    }

    void testSerializeArray() {
        QJsonArray arr;
        arr.append(1);
        arr.append("two");

        auto bytes = JsonSerializer::serialize(arr);
        QVERIFY(!bytes.isEmpty());
    }

    void testIsValid() {
        QVERIFY(JsonSerializer::isValid(R"({"valid": true})"));
        QVERIFY(!JsonSerializer::isValid("not json at all{"));
        QVERIFY(JsonSerializer::isValid("[]"));
    }

    void testCompactVsIndented() {
        QJsonObject obj;
        obj["key"] = "value";

        auto compact = JsonSerializer::serialize(obj, true);
        auto indented = JsonSerializer::serialize(obj, false);

        QVERIFY(indented.size() > compact.size());
        QVERIFY(!compact.contains('\n'));
    }
};

QTEST_MAIN(TestJsonSerializer)
#include "test_json_serializer.moc"
