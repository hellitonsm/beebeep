//////////////////////////////////////////////////////////////////////
//
// BeeBEEP Copyright (C) 2010-2023 Marco Mastroddi
//
// BeeBEEP is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published
// by the Free Software Foundation, either version 3 of the License,
// or (at your option) any later version.
//
// BeeBEEP is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with BeeBEEP. If not, see <http://www.gnu.org/licenses/>.
//
//////////////////////////////////////////////////////////////////////

#include <QTest>
#include "Message.h"

class TestMessage : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void testDefaultConstructor();
    void testParameterizedConstructor();
    void testCopyConstructor();
    void testAssignment();
    void testTypeEnum();
    void testFlagEnum();
    void testSetGetType();
    void testSetGetId();
    void testSetGetData();
    void testSetGetText();
    void testSetGetTimestamp();
    void testAddFlag();
    void testHasFlag();
    void testMultipleFlags();
    void testIsValid();
    void testImportant();
    void testDelayed();
    void testSourceCode();
    void testSetFlags();
    void cleanupTestCase();
};

void TestMessage::initTestCase() {}

void TestMessage::testDefaultConstructor()
{
    Message m;
    QCOMPARE(m.type(), Message::Undefined);
    QCOMPARE(m.id(), (VNumber)0);
    QVERIFY(!m.isValid());
    QVERIFY(m.data().isEmpty());
    QVERIFY(m.text().isEmpty());
}

void TestMessage::testParameterizedConstructor()
{
    Message m(Message::Chat, 1001, "Hello, world!");
    QCOMPARE(m.type(), Message::Chat);
    QCOMPARE(m.id(), (VNumber)1001);
    QCOMPARE(m.text(), QString("Hello, world!"));
    QVERIFY(m.isValid());
}

void TestMessage::testCopyConstructor()
{
    Message m1(Message::System, 42, "Test");
    m1.addFlag(Message::Private);
    m1.addFlag(Message::Important);

    Message m2(m1);
    QCOMPARE(m2.type(), Message::System);
    QCOMPARE(m2.id(), (VNumber)42);
    QCOMPARE(m2.text(), QString("Test"));
    QVERIFY(m2.hasFlag(Message::Private));
    QVERIFY(m2.isImportant());
}

void TestMessage::testAssignment()
{
    Message m1(Message::File, 200, "file.txt");
    m1.addFlag(Message::Request);
    Message m2;
    m2 = m1;
    QCOMPARE(m2.type(), Message::File);
    QCOMPARE(m2.id(), (VNumber)200);
    QVERIFY(m2.hasFlag(Message::Request));
}

void TestMessage::testTypeEnum()
{
    // Verify that all message types exist and can be assigned
    QVERIFY(Message::Undefined == 0);

    // Test a few key types
    Message chat(Message::Chat, 0, "");
    QCOMPARE(chat.type(), Message::Chat);

    Message sys(Message::System, 0, "");
    QCOMPARE(sys.type(), Message::System);

    Message file(Message::File, 0, "");
    QCOMPARE(file.type(), Message::File);

    Message buzz(Message::Buzz, 0, "");
    QCOMPARE(buzz.type(), Message::Buzz);

    Message test_msg(Message::Test, 0, "");
    QCOMPARE(test_msg.type(), Message::Test);
}

void TestMessage::testFlagEnum()
{
    Message m(Message::Chat, 1, "test");
    QVERIFY(!m.hasFlag(Message::Private));
    QVERIFY(!m.isImportant());
    QVERIFY(!m.isSourceCode());

    m.addFlag(Message::Private);
    QVERIFY(m.hasFlag(Message::Private));
}

void TestMessage::testSetGetType()
{
    Message m;
    m.setType(Message::User);
    QCOMPARE(m.type(), Message::User);

    m.setType(Message::Group);
    QCOMPARE(m.type(), Message::Group);
}

void TestMessage::testSetGetId()
{
    Message m;
    m.setId(99999);
    QCOMPARE(m.id(), (VNumber)99999);

    m.setId(0);
    QCOMPARE(m.id(), (VNumber)0);
}

void TestMessage::testSetGetData()
{
    Message m;
    QString test_data = "some binary data representation";
    m.setData(test_data);
    QCOMPARE(m.data(), test_data);
}

void TestMessage::testSetGetText()
{
    Message m;
    QString test_text = "Hello, this is a chat message!";
    m.setText(test_text);
    QCOMPARE(m.text(), test_text);
}

void TestMessage::testSetGetTimestamp()
{
    Message m;
    QDateTime now = QDateTime::currentDateTimeUtc();
    m.setTimestamp(now);
    QCOMPARE(m.timestamp(), now);
}

void TestMessage::testAddFlag()
{
    Message m(Message::Chat, 1, "flag test");
    m.addFlag(Message::Private);
    QVERIFY(m.hasFlag(Message::Private));

    m.addFlag(Message::Request);
    QVERIFY(m.hasFlag(Message::Request));
    QVERIFY(m.hasFlag(Message::Private)); // Previous flag still set
}

void TestMessage::testHasFlag()
{
    Message m(Message::Chat, 1, "test");
    QVERIFY(!m.hasFlag(Message::Private));
    QVERIFY(!m.hasFlag(Message::Auto));
    QVERIFY(!m.hasFlag(Message::Delete));
}

void TestMessage::testMultipleFlags()
{
    Message m(Message::Group, 100, "group message");
    m.addFlag(Message::Private);
    m.addFlag(Message::Request);
    m.addFlag(Message::Important);
    m.addFlag(Message::GroupChat);

    QVERIFY(m.hasFlag(Message::Private));
    QVERIFY(m.hasFlag(Message::Request));
    QVERIFY(m.hasFlag(Message::GroupChat));
    QVERIFY(m.isImportant());
    QCOMPARE(m.type(), Message::Group);
}

void TestMessage::testIsValid()
{
    Message m1;
    QVERIFY(!m1.isValid());

    Message m2(Message::Beep, 1, "");
    QVERIFY(m2.isValid());
}

void TestMessage::testImportant()
{
    Message m(Message::Chat, 1, "important!");
    QVERIFY(!m.isImportant());
    m.setImportant();
    QVERIFY(m.isImportant());
}

void TestMessage::testDelayed()
{
    Message m(Message::Chat, 1, "delayed");
    QVERIFY(!m.isDelayed());
    m.setDelayed();
    QVERIFY(m.isDelayed());
}

void TestMessage::testSourceCode()
{
    Message m(Message::Chat, 1, "code");
    QVERIFY(!m.isSourceCode());
    m.setSourceCode();
    QVERIFY(m.isSourceCode());
}

void TestMessage::testSetFlags()
{
    Message m(Message::Chat, 1, "flags test");
    int all_flags = (1 << Message::Private) | (1 << Message::Auto);
    m.setFlags(all_flags);
    QVERIFY(m.hasFlag(Message::Private));
    QVERIFY(m.hasFlag(Message::Auto));
    QVERIFY(!m.hasFlag(Message::Request));
}

void TestMessage::cleanupTestCase() {}

// Standalone test function
int test_message()
{
    TestMessage tc;
    return QTest::qExec(&tc);
}

#include "test_message.moc"
