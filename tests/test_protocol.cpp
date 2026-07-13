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
#include "Protocol.h"
#include "NetworkAddress.h"
#include "Version.h"

class TestProtocol : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void testProtocolSingleton();
    void testMessageByteRoundtrip();
    void testPingPong();
    void testBroadcastMessage();
    void testSystemMessage();
    void testBuzzMessage();
    void testNewId();
    void testProtocolVersion();
    void testDatastreamMaxVersion();
    void testMessageMinimumSize();
};

void TestProtocol::initTestCase()
{
    // Protocol is a singleton, ensure it's initialized
    Protocol::instance();
    QVERIFY(true);
}

void TestProtocol::cleanupTestCase()
{
    Protocol::close();
}

void TestProtocol::testProtocolSingleton()
{
    Protocol& p1 = Protocol::instance();
    Protocol& p2 = Protocol::instance();
    QVERIFY(&p1 == &p2);
}

void TestProtocol::testMessageByteRoundtrip()
{
    Protocol& proto = Protocol::instance();

    // Create a chat message, serialize it, deserialize it, and verify
    Message original(Message::Chat, proto.newId(), "Hello BeeBEEP!");
    original.addFlag(Message::Private);
    original.addFlag(Message::Important);

    int proto_version = BEEBEEP_PROTO_VERSION;
    QByteArray serialized = proto.fromMessage(original, proto_version);
    QVERIFY(!serialized.isEmpty());
    QVERIFY(serialized.size() >= proto.messageMinimumSize());

    Message deserialized = proto.toMessage(serialized, proto_version);
    QCOMPARE(deserialized.type(), original.type());
    QCOMPARE(deserialized.id(), original.id());
    QCOMPARE(deserialized.text(), original.text());
    QVERIFY(deserialized.hasFlag(Message::Private));
    QVERIFY(deserialized.isImportant());
    QVERIFY(deserialized.isValid());
}

void TestProtocol::testPingPong()
{
    Protocol& proto = Protocol::instance();
    int proto_version = BEEBEEP_PROTO_VERSION;

    // Test ping
    QByteArray ping_bytes = proto.pingMessage();
    QVERIFY(!ping_bytes.isEmpty());
    Message ping_msg = proto.toMessage(ping_bytes, proto_version);
    QCOMPARE(ping_msg.type(), Message::Ping);

    // Test pong
    QByteArray pong_bytes = proto.pongMessage();
    QVERIFY(!pong_bytes.isEmpty());
    Message pong_msg = proto.toMessage(pong_bytes, proto_version);
    QCOMPARE(pong_msg.type(), Message::Pong);
}

void TestProtocol::testBroadcastMessage()
{
    Protocol& proto = Protocol::instance();
    QHostAddress test_ha("192.168.1.100");

    QByteArray broadcast_bytes = proto.broadcastMessage(test_ha);
    QVERIFY(!broadcast_bytes.isEmpty());

    Message broadcast_msg = proto.toMessage(broadcast_bytes, BEEBEEP_PROTO_VERSION);
    QVERIFY(broadcast_msg.isValid());

    QHostAddress extracted_ha = proto.hostAddressFromBroadcastMessage(broadcast_msg);
    QCOMPARE(extracted_ha, test_ha);
}

void TestProtocol::testSystemMessage()
{
    Protocol& proto = Protocol::instance();
    Message sys_msg = proto.systemMessage("User connected");
    QCOMPARE(sys_msg.type(), Message::System);
    QCOMPARE(sys_msg.id(), (VNumber)ID_SYSTEM_MESSAGE);
    QCOMPARE(sys_msg.text(), QString("User connected"));
    QVERIFY(sys_msg.isValid());
}

void TestProtocol::testBuzzMessage()
{
    Protocol& proto = Protocol::instance();
    Message buzz = proto.buzzMessage();
    QCOMPARE(buzz.type(), Message::Buzz);
    QCOMPARE(buzz.id(), (VNumber)ID_BUZZ_MESSAGE);
    QCOMPARE(buzz.text(), QString("*"));
    QVERIFY(buzz.isValid());
}

void TestProtocol::testNewId()
{
    Protocol& proto = Protocol::instance();
    VNumber id1 = proto.newId();
    VNumber id2 = proto.newId();
    QVERIFY(id2 > id1);
    QVERIFY(proto.currentId() >= id2);
}

void TestProtocol::testProtocolVersion()
{
    QVERIFY(BEEBEEP_PROTO_VERSION > 0);
}

void TestProtocol::testDatastreamMaxVersion()
{
    Protocol& proto = Protocol::instance();
    QVERIFY(proto.datastreamMaxVersion() > 0);
}

void TestProtocol::testMessageMinimumSize()
{
    Protocol& proto = Protocol::instance();
    QCOMPARE(proto.messageMinimumSize(), 10);
}

// Standalone test function
int test_protocol()
{
    TestProtocol tc;
    return QTest::qExec(&tc);
}

#include "test_protocol.moc"
