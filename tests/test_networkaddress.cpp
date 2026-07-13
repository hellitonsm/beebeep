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
#include "NetworkAddress.h"

class TestNetworkAddress : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void testDefaultConstructor();
    void testParameterizedConstructor();
    void testCopyConstructor();
    void testAssignment();
    void testEquality();
    void testIsHostAddressValid();
    void testIsHostPortValid();
    void testIsIPv4Address();
    void testIsIPv6Address();
    void testIsLoopback();
    void testSetGetHostAddress();
    void testSetGetHostPort();
    void testSetGetInfo();
    void testFromString();
    void testToString();
    void testIsProtocolValid();
    void testIsLinkLocal();
    void cleanupTestCase();
};

void TestNetworkAddress::initTestCase()
{
    // No special setup needed
}

void TestNetworkAddress::testDefaultConstructor()
{
    NetworkAddress na;
    QVERIFY(!na.isHostAddressValid());
    QVERIFY(!na.isHostPortValid());
    QVERIFY(!na.isProtocolValid());
}

void TestNetworkAddress::testParameterizedConstructor()
{
    QHostAddress ha("192.168.1.1");
    NetworkAddress na(ha, 6475);
    QCOMPARE(na.hostAddress(), ha);
    QCOMPARE(na.hostPort(), (quint16)6475);
    QVERIFY(na.isHostAddressValid());
    QVERIFY(na.isHostPortValid());
    QVERIFY(na.isIPv4Address());
    QVERIFY(!na.isIPv6Address());
}

void TestNetworkAddress::testCopyConstructor()
{
    NetworkAddress na1(QHostAddress("10.0.0.1"), 1234);
    NetworkAddress na2(na1);
    QCOMPARE(na2.hostAddress(), na1.hostAddress());
    QCOMPARE(na2.hostPort(), na1.hostPort());
    QVERIFY(na2 == na1);
}

void TestNetworkAddress::testAssignment()
{
    NetworkAddress na1(QHostAddress("10.0.0.2"), 5678);
    NetworkAddress na2;
    na2 = na1;
    QCOMPARE(na2.hostAddress(), na1.hostAddress());
    QCOMPARE(na2.hostPort(), na1.hostPort());
}

void TestNetworkAddress::testEquality()
{
    NetworkAddress na1(QHostAddress("192.168.1.1"), 6475);
    NetworkAddress na2(QHostAddress("192.168.1.1"), 6475);
    NetworkAddress na3(QHostAddress("192.168.1.2"), 6475);
    QVERIFY(na1 == na2);
    QVERIFY(!(na1 == na3));
}

void TestNetworkAddress::testIsHostAddressValid()
{
    NetworkAddress na1;
    QVERIFY(!na1.isHostAddressValid());
    NetworkAddress na2(QHostAddress("1.2.3.4"), 80);
    QVERIFY(na2.isHostAddressValid());
}

void TestNetworkAddress::testIsHostPortValid()
{
    NetworkAddress na1(QHostAddress("1.2.3.4"), 0);
    QVERIFY(!na1.isHostPortValid());
    NetworkAddress na2(QHostAddress("1.2.3.4"), 80);
    QVERIFY(na2.isHostPortValid());
}

void TestNetworkAddress::testIsIPv4Address()
{
    NetworkAddress na1(QHostAddress("192.168.1.1"), 80);
    QVERIFY(na1.isIPv4Address());
    QVERIFY(!na1.isIPv6Address());
}

void TestNetworkAddress::testIsIPv6Address()
{
    NetworkAddress na1(QHostAddress("::1"), 80);
    QVERIFY(na1.isIPv6Address());
    QVERIFY(!na1.isIPv4Address());

    NetworkAddress na2(QHostAddress("fe80::1"), 80);
    QVERIFY(na2.isIPv6Address());
}

void TestNetworkAddress::testIsLoopback()
{
    NetworkAddress na1(QHostAddress("127.0.0.1"), 80);
    QVERIFY(na1.isLoopback());

    NetworkAddress na2(QHostAddress("::1"), 80);
    QVERIFY(na2.isLoopback());

    NetworkAddress na3(QHostAddress("192.168.1.1"), 80);
    QVERIFY(!na3.isLoopback());
}

void TestNetworkAddress::testSetGetHostAddress()
{
    NetworkAddress na;
    QHostAddress ha("10.0.0.5");
    na.setHostAddress(ha);
    QCOMPARE(na.hostAddress(), ha);
}

void TestNetworkAddress::testSetGetHostPort()
{
    NetworkAddress na;
    na.setHostPort(8080);
    QCOMPARE(na.hostPort(), (quint16)8080);
}

void TestNetworkAddress::testSetGetInfo()
{
    NetworkAddress na;
    na.setInfo("office-pc");
    QCOMPARE(na.info(), QString("office-pc"));
}

void TestNetworkAddress::testFromString()
{
    NetworkAddress na = NetworkAddress::fromString("192.168.1.100:6475");
    QCOMPARE(na.hostAddress(), QHostAddress("192.168.1.100"));
    QCOMPARE(na.hostPort(), (quint16)6475);
}

void TestNetworkAddress::testToString()
{
    NetworkAddress na(QHostAddress("10.0.0.50"), 12345);
    QString s = na.toString();
    QVERIFY(s.contains("10.0.0.50"));
    QVERIFY(s.contains("12345"));
}

void TestNetworkAddress::testIsProtocolValid()
{
    NetworkAddress na1(QHostAddress("192.168.1.1"), 80);
    QVERIFY(na1.isProtocolValid());

    NetworkAddress na2;
    QVERIFY(!na2.isProtocolValid());
}

void TestNetworkAddress::testIsLinkLocal()
{
    NetworkAddress na1(QHostAddress("169.254.1.1"), 80);
    QVERIFY(na1.isLinkLocal());

    NetworkAddress na2(QHostAddress("192.168.1.1"), 80);
    QVERIFY(!na2.isLinkLocal());
}

void TestNetworkAddress::cleanupTestCase()
{
    // No special cleanup needed
}

// Standalone test function
int test_networkaddress()
{
    TestNetworkAddress tc;
    return QTest::qExec(&tc);
}

// Include the moc generated file
#include "test_networkaddress.moc"
