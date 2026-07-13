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
#include "User.h"
#include "UserRecord.h"
#include "VCard.h"
#include "Group.h"
#include "Config.h"

class TestUser : public QObject
{
    Q_OBJECT

private slots:
    void testDefaultConstructor();
    void testParameterizedConstructor();
    void testCopyConstructor();
    void testAssignment();
    void testEquality();
    void testIsValid();
    void testIsLocal();
    void testSetGetName();
    void testSetGetStatus();
    void testIsStatusConnected();
    void testSetGetAccountName();
    void testSetGetDomainName();
    void testSetGetVersion();
    void testSetGetHash();
    void testSetGetColor();
    void testSetGetNetworkAddress();
    void testSetGetVCard();
    void testSetGetWorkgroups();
    void testSetGetLocalHostName();
    void testIsFavorite();
    void testStatusEnum();
    void testGroupDefault();
    void testGroupUsers();
    void testGroupChatType();
    void testVCardDefault();
    void testVCardSetters();
    void testUserRecordDefault();
    void testUserRecordSetters();
};

void TestUser::testDefaultConstructor()
{
    User u;
    QVERIFY(!u.isValid());
    QVERIFY(!u.isLocal());
    QCOMPARE(u.status(), (int)User::Offline);
    QVERIFY(u.name().isEmpty());
}

void TestUser::testParameterizedConstructor()
{
    User u(42);
    QVERIFY(u.isValid());
    QCOMPARE(u.id(), (VNumber)42);
    QVERIFY(!u.isLocal());

    User local(ID_LOCAL_USER);
    QVERIFY(local.isLocal());
}

void TestUser::testCopyConstructor()
{
    User u1(100);
    u1.setName("Alice");
    u1.setStatus(User::Online);
    u1.setAccountName("alice@domain.com");

    User u2(u1);
    QCOMPARE(u2.id(), (VNumber)100);
    QCOMPARE(u2.name(), QString("Alice"));
    QCOMPARE(u2.status(), (int)User::Online);
    QCOMPARE(u2.accountName(), QString("alice@domain.com"));
}

void TestUser::testAssignment()
{
    User u1(200);
    u1.setName("Bob");
    User u2;
    u2 = u1;
    QCOMPARE(u2.id(), (VNumber)200);
    QCOMPARE(u2.name(), QString("Bob"));
}

void TestUser::testEquality()
{
    User u1(1);
    User u2(1);
    User u3(2);
    QVERIFY(u1 == u2);
    QVERIFY(!(u1 == u3));
    QVERIFY(u1 != u3);
}

void TestUser::testIsValid()
{
    User u1;
    QVERIFY(!u1.isValid());
    User u2(1);
    QVERIFY(u2.isValid());
}

void TestUser::testIsLocal()
{
    User u1(1);
    QVERIFY(u1.isLocal());
    User u2(100);
    QVERIFY(!u2.isLocal());
}

void TestUser::testSetGetName()
{
    User u(1);
    u.setName("Charlie");
    QCOMPARE(u.name(), QString("Charlie"));
}

void TestUser::testSetGetStatus()
{
    User u(1);
    u.setStatus(User::Online);
    QCOMPARE(u.status(), (int)User::Online);
    u.setStatus(User::Busy);
    QCOMPARE(u.status(), (int)User::Busy);
    u.setStatus(User::Away);
    QCOMPARE(u.status(), (int)User::Away);
}

void TestUser::testIsStatusConnected()
{
    User u(1);
    QVERIFY(!u.isStatusConnected());
    u.setStatus(User::Online);
    QVERIFY(u.isStatusConnected());
    u.setStatus(User::Offline);
    QVERIFY(!u.isStatusConnected());
}

void TestUser::testSetGetAccountName()
{
    User u(1);
    u.setAccountName("user@example.com");
    QCOMPARE(u.accountName(), QString("user@example.com"));
}

void TestUser::testSetGetDomainName()
{
    User u(1);
    u.setDomainName("WORKGROUP");
    QCOMPARE(u.domainName(), QString("WORKGROUP"));
}

void TestUser::testSetGetVersion()
{
    User u(1);
    u.setVersion("5.9.1");
    QCOMPARE(u.version(), QString("5.9.1"));
}

void TestUser::testSetGetHash()
{
    User u(1);
    u.setHash("abc123def456");
    QCOMPARE(u.hash(), QString("abc123def456"));
}

void TestUser::testSetGetColor()
{
    User u(1);
    u.setColor("#FF5733");
    QCOMPARE(u.color(), QString("#FF5733"));
}

void TestUser::testSetGetNetworkAddress()
{
    User u(1);
    NetworkAddress na(QHostAddress("10.0.0.1"), 6475);
    u.setNetworkAddress(na);
    QCOMPARE(u.networkAddress(), na);
}

void TestUser::testSetGetVCard()
{
    User u(1);
    VCard vc;
    vc.setNickName("TestUser");
    vc.setInfo("Test info");
    u.setVCard(vc);
    QCOMPARE(u.vCard().nickName(), QString("TestUser"));
    QCOMPARE(u.vCard().info(), QString("Test info"));
}

void TestUser::testSetGetWorkgroups()
{
    User u(1);
    QStringList wgs = {"TI", "RH"};
    u.setWorkgroups(wgs);
    QCOMPARE(u.workgroups(), wgs);
}

void TestUser::testSetGetLocalHostName()
{
    User u(1);
    u.setLocalHostName("DESKTOP-ABC123");
    QCOMPARE(u.localHostName(), QString("DESKTOP-ABC123"));
}

void TestUser::testIsFavorite()
{
    User u(1);
    QVERIFY(!u.isFavorite());
    u.setIsFavorite(true);
    QVERIFY(u.isFavorite());
}

void TestUser::testStatusEnum()
{
    QCOMPARE((int)User::Offline, 0);
    QCOMPARE((int)User::Online, 1);
    QCOMPARE((int)User::Busy, 2);
    QCOMPARE((int)User::Away, 3);
}

void TestUser::testGroupDefault()
{
    Group g;
    QVERIFY(!g.isValid());
    QVERIFY(g.name().isEmpty());
    QCOMPARE(g.chatType(), Group::DefaultChat);
}

void TestUser::testGroupUsers()
{
    Group g;
    g.addUser(1);
    g.addUser(2);
    g.addUser(3);
    QVERIFY(g.hasUser(1));
    QVERIFY(g.hasUser(2));
    QVERIFY(g.hasUser(3));
    QVERIFY(!g.hasUser(4));

    QList<VNumber> users = g.usersId();
    QCOMPARE(users.size(), 3);

    g.removeUser(2);
    QVERIFY(!g.hasUser(2));
}

void TestUser::testGroupChatType()
{
    Group g;
    g.setChatType(Group::PrivateChat);
    QCOMPARE(g.chatType(), Group::PrivateChat);

    g.setChatType(Group::GroupChat);
    QCOMPARE(g.chatType(), Group::GroupChat);

    g.setChatType(Group::DefaultChat);
    QCOMPARE(g.chatType(), Group::DefaultChat);
}

void TestUser::testVCardDefault()
{
    VCard vc;
    QVERIFY(!vc.isValid());
    QVERIFY(vc.nickName().isEmpty());
    QVERIFY(vc.hasOnlyNickName());
}

void TestUser::testVCardSetters()
{
    VCard vc;
    vc.setNickName("John");
    vc.setFirstName("John");
    vc.setLastName("Doe");
    vc.setEmail("john@example.com");
    vc.setPhoneNumber("+1-555-1234");
    vc.setInfo("Software Developer");

    QCOMPARE(vc.nickName(), QString("John"));
    QCOMPARE(vc.firstName(), QString("John"));
    QCOMPARE(vc.lastName(), QString("Doe"));
    QCOMPARE(vc.email(), QString("john@example.com"));
    QCOMPARE(vc.phoneNumber(), QString("+1-555-1234"));
    QCOMPARE(vc.info(), QString("Software Developer"));
    QVERIFY(vc.hasFullName());
}

void TestUser::testUserRecordDefault()
{
    UserRecord ur;
    QVERIFY(ur.name().isEmpty());
    QVERIFY(!ur.networkAddress().isHostAddressValid());
}

void TestUser::testUserRecordSetters()
{
    UserRecord ur;
    ur.setName("testuser");
    ur.setNetworkAddress(NetworkAddress(QHostAddress("10.0.0.1"), 6475));

    QCOMPARE(ur.name(), QString("testuser"));
    QCOMPARE(ur.networkAddress().hostAddress(), QHostAddress("10.0.0.1"));
    QCOMPARE(ur.networkAddress().hostPort(), (quint16)6475);
}

// Standalone test function
int test_user()
{
    TestUser tc;
    return QTest::qExec(&tc);
}

#include "test_user.moc"
