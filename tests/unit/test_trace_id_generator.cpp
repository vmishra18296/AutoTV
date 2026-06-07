#include <QtTest>
#include <QtConcurrent>
#include "core/tracing/trace_id_generator.h"

using namespace AutoTV;

class TestTraceIdGenerator : public QObject {
    Q_OBJECT

private slots:
    void testGenerateTraceId_ReturnsValidLength() {
        auto id = TraceIdGenerator::instance().generateTraceId();
        QCOMPARE(id.length(), 32);
    }

    void testGenerateTraceId_IsHexString() {
        auto id = TraceIdGenerator::instance().generateTraceId();
        QRegularExpression hexRegex("^[0-9a-f]{32}$");
        QVERIFY(hexRegex.match(id).hasMatch());
    }

    void testGenerateTraceId_IsUnique() {
        QSet<QString> ids;
        for (int i = 0; i < 10000; ++i) {
            ids.insert(TraceIdGenerator::instance().generateTraceId());
        }
        QCOMPARE(ids.size(), 10000);
    }

    void testGenerateSpanId_ReturnsValidLength() {
        auto id = TraceIdGenerator::instance().generateSpanId();
        QCOMPARE(id.length(), 16);
    }

    void testGenerateSpanId_IsHexString() {
        auto id = TraceIdGenerator::instance().generateSpanId();
        QRegularExpression hexRegex("^[0-9a-f]{16}$");
        QVERIFY(hexRegex.match(id).hasMatch());
    }

    void testGenerateSpanId_IsUnique() {
        QSet<QString> ids;
        for (int i = 0; i < 10000; ++i) {
            ids.insert(TraceIdGenerator::instance().generateSpanId());
        }
        QCOMPARE(ids.size(), 10000);
    }

    void testGenerateSessionId_IsValidUuid() {
        auto id = TraceIdGenerator::instance().generateSessionId();
        QVERIFY(!id.isEmpty());
        QCOMPARE(id.length(), 36); // UUID without braces: xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx
    }

    void testThreadSafety() {
        // Generate IDs from multiple threads concurrently
        QSet<QString> allIds;
        QMutex mutex;
        QList<QFuture<void>> futures;

        for (int t = 0; t < 4; ++t) {
            futures.append(QtConcurrent::run([&]() {
                for (int i = 0; i < 1000; ++i) {
                    auto id = TraceIdGenerator::instance().generateTraceId();
                    QMutexLocker lock(&mutex);
                    allIds.insert(id);
                }
            }));
        }

        for (auto& f : futures) f.waitForFinished();
        QCOMPARE(allIds.size(), 4000);
    }
};

QTEST_MAIN(TestTraceIdGenerator)
#include "test_trace_id_generator.moc"
