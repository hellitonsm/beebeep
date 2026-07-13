#include <QTest>
#include <QDateTime>
#include <QDate>
#include <QDebug>
#include <QLocale>

class TestDatestamp : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void testTimestampOnlyShowsTime();
    void testDatestampOnlyShowsDate();
    void testBothFlagsShowsDateTime();
    void testNeitherFlagShowsEmpty();
    void testDatestampForcesDateOnToday();
    void testDifferentDateForcesDateWithoutDatestamp();
    void testTimestampFormat24h();
    void testTimestampFormat12hAP();
    void testFullFormat24h();
    void testFullFormat12hAP();
    void testDifferentDateWithDatestamp();
    void testTimestampAndDifferentDate();
    void cleanupTestCase();
};

void TestDatestamp::initTestCase() {}

static QString formatDateTime(const QDateTime& dt, bool show_timestamp, bool show_datestamp, bool use_ap = false)
{
    QString fmt;
    if (show_datestamp || dt.date() != QDate::currentDate())
        fmt += "yyyy-MM-dd";
    if (show_timestamp) {
        if (!fmt.isEmpty())
            fmt += " ";
        fmt += use_ap ? "h:mm:ss ap" : "hh:mm:ss";
    }
    if (fmt.isEmpty())
        return QString();
    return use_ap ? QLocale("en_US").toString(dt, fmt) : dt.toString(fmt);
}

void TestDatestamp::testTimestampOnlyShowsTime()
{
    QDateTime dt(QDate::currentDate(), QTime(14, 30, 0));
    QString result = formatDateTime(dt, true, false, false);
    QCOMPARE(result, QString("14:30:00"));
}

void TestDatestamp::testDatestampOnlyShowsDate()
{
    QDateTime dt(QDate(2024, 6, 15), QTime(14, 30, 0));
    QString result = formatDateTime(dt, false, true, false);
    QCOMPARE(result, QString("2024-06-15"));
}

void TestDatestamp::testBothFlagsShowsDateTime()
{
    QDateTime dt(QDate(2024, 6, 15), QTime(14, 30, 0));
    QString result = formatDateTime(dt, true, true, false);
    QCOMPARE(result, QString("2024-06-15 14:30:00"));
}

void TestDatestamp::testNeitherFlagShowsEmpty()
{
    QDateTime dt(QDate::currentDate(), QTime(14, 30, 0));
    QString result = formatDateTime(dt, false, false, false);
    QVERIFY(result.isEmpty());
}

void TestDatestamp::testDatestampForcesDateOnToday()
{
    QDateTime dt(QDate::currentDate(), QTime(10, 0, 0));
    QString no_datestamp = formatDateTime(dt, true, false, false);
    QString with_datestamp = formatDateTime(dt, true, true, false);
    QVERIFY(!no_datestamp.contains("202"));
    QVERIFY(with_datestamp.contains("202"));
}

void TestDatestamp::testDifferentDateForcesDateWithoutDatestamp()
{
    QDateTime dt(QDate(2023, 1, 1), QTime(10, 0, 0));
    QString result = formatDateTime(dt, true, false, false);
    QVERIFY(result.startsWith("2023-01-01"));
}

void TestDatestamp::testTimestampFormat24h()
{
    QDateTime dt(QDate::currentDate(), QTime(3, 5, 9));
    QString result = formatDateTime(dt, true, false, false);
    QCOMPARE(result, QString("03:05:09"));
}

void TestDatestamp::testTimestampFormat12hAP()
{
    QDateTime dt(QDate::currentDate(), QTime(15, 30, 0));
    QString result = formatDateTime(dt, true, false, true);
    QVERIFY(result.contains("3:30:00"));
    QVERIFY(result.contains("pm"));
}

void TestDatestamp::testFullFormat24h()
{
    QDateTime dt(QDate(2024, 12, 25), QTime(8, 15, 45));
    QString result = formatDateTime(dt, true, true, false);
    QCOMPARE(result, QString("2024-12-25 08:15:45"));
}

void TestDatestamp::testFullFormat12hAP()
{
    QDateTime dt(QDate(2024, 12, 25), QTime(8, 15, 45));
    QString result = formatDateTime(dt, true, true, true);
    QVERIFY(result.contains("2024-12-25"));
    QVERIFY(result.contains("8:15:45"));
    QVERIFY(result.contains("am"));
}

void TestDatestamp::testDifferentDateWithDatestamp()
{
    QDateTime dt(QDate(2023, 6, 15), QTime(14, 30, 0));
    QString result = formatDateTime(dt, false, true, false);
    QCOMPARE(result, QString("2023-06-15"));
}

void TestDatestamp::testTimestampAndDifferentDate()
{
    QDateTime dt(QDate(2023, 6, 15), QTime(14, 30, 0));
    QString result = formatDateTime(dt, true, false, false);
    QVERIFY(result.startsWith("2023-06-15"));
    QVERIFY(result.contains("14:30:00"));
}

void TestDatestamp::cleanupTestCase() {}

int test_datestamp()
{
    TestDatestamp tc;
    return QTest::qExec(&tc);
}

#include "test_datestamp.moc"
