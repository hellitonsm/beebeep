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
#include "Version.h"
#include "FileInfo.h"

// ECDH generate methods are protected in Protocol, so we test
// through the public API: helloMessage (which embeds public keys),
// createCipherKey, and encrypt/decrypt.

class TestEcdh : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void testHelloMessage();
    void testTestQuestionAnswer();
    void testWriteMessage();
    void testFileInfoRoundtrip();
    void testCreateCipherKey();
    void testEncryptDecrypt();
    void cleanupTestCase();
};

void TestEcdh::initTestCase()
{
    Protocol::instance();
}

void TestEcdh::testHelloMessage()
{
    Protocol& proto = Protocol::instance();

    // helloMessage generates keys internally and embeds the public key
    QByteArray hello = proto.helloMessage("dummy_public_key_placeholder", true, true);
    QVERIFY(!hello.isEmpty());

    Message hello_msg = proto.toMessage(hello, BEEBEEP_PROTO_VERSION);
    QCOMPARE(hello_msg.type(), Message::Hello);

    // Verify public key can be extracted (helloMessage stores it in the message)
    QString extracted_pub = proto.publicKey(hello_msg);
    QVERIFY(!extracted_pub.isEmpty());
}

void TestEcdh::testTestQuestionAnswer()
{
    Protocol& proto = Protocol::instance();
    NetworkAddress na(QHostAddress("192.168.1.50"), 6475);

    // Test question message
    QByteArray question = proto.testQuestionMessage(na);
    QVERIFY(!question.isEmpty());

    Message q_msg = proto.toMessage(question, BEEBEEP_PROTO_VERSION);
    QVERIFY(proto.isTestQuestionMessage(q_msg));

    // Verify address extraction from question
    NetworkAddress extracted_na = proto.networkAddressFromTestMessage(q_msg);
    QCOMPARE(extracted_na.hostAddress(), na.hostAddress());
    QCOMPARE(extracted_na.hostPort(), na.hostPort());

    // Test answer message
    QByteArray answer = proto.testAnswerMessage(na, true, "Connection OK");
    QVERIFY(!answer.isEmpty());

    Message a_msg = proto.toMessage(answer, BEEBEEP_PROTO_VERSION);
    QVERIFY(proto.isTestAnswerMessage(a_msg));
}

void TestEcdh::testWriteMessage()
{
    Protocol& proto = Protocol::instance();
    Message wm = proto.writingMessage("private-chat-id-123");
    QCOMPARE(wm.id(), (VNumber)ID_WRITING_MESSAGE);
    QCOMPARE(wm.text(), QString("private-chat-id-123"));

    // Verify it has correct flags
    QVERIFY(wm.hasFlag(Message::Private));
    QVERIFY(wm.hasFlag(Message::UserWriting));
}

void TestEcdh::testFileInfoRoundtrip()
{
    Protocol& proto = Protocol::instance();

    // Create a FileInfo using the public constructor (VNumber, TransferType)
    FileInfo fi(42, FileInfo::Upload);
    fi.setName("document.txt");
    fi.setSuffix("txt");
    fi.setSize(1024);
    fi.setFileHash("md5hash123");

    // fileInfoToMessage creates a serializable Message from FileInfo
    Message fi_msg = proto.fileInfoToMessage(fi, BEEBEEP_PROTO_VERSION);
    QVERIFY(fi_msg.isValid());
    QCOMPARE(fi_msg.id(), (VNumber)42);

    // Roundtrip back to FileInfo
    FileInfo fi_deserialized = proto.fileInfoFromMessage(fi_msg, BEEBEEP_PROTO_VERSION);
    QCOMPARE(fi_deserialized.id(), fi.id());
    QCOMPARE(fi_deserialized.name(), fi.name());
    QCOMPARE(fi_deserialized.size(), fi.size());
    QCOMPARE(fi_deserialized.suffix(), fi.suffix());
}

void TestEcdh::testCreateCipherKey()
{
    Protocol& proto = Protocol::instance();

    // Test that createCipherKey works with hex key strings
    // The method takes two hex strings and produces a cipher key
    QByteArray key1_hex = QByteArray("abcdef0123456789abcdef0123456789");
    QByteArray key2_hex = QByteArray("fedcba9876543210fedcba9876543210");

    QByteArray cipher_key = proto.createCipherKey(
        QString::fromLatin1(key1_hex),
        QString::fromLatin1(key2_hex),
        DATASTREAM_VERSION_2
    );

    QVERIFY(!cipher_key.isEmpty());
    QVERIFY(cipher_key.size() > 0);
}

void TestEcdh::testEncryptDecrypt()
{
    Protocol& proto = Protocol::instance();

    // Create a cipher key from two hex key strings
    QByteArray key1_hex = QByteArray("abcdef0123456789abcdef0123456789");
    QByteArray key2_hex = QByteArray("fedcba9876543210fedcba9876543210");

    QByteArray cipher_key = proto.createCipherKey(
        QString::fromLatin1(key1_hex),
        QString::fromLatin1(key2_hex),
        DATASTREAM_VERSION_2
    );
    QVERIFY(!cipher_key.isEmpty());

    // Test encrypt/decrypt roundtrip
    QString original_text = "Hello, this is a secret message!";
    QByteArray plaintext = original_text.toUtf8();

    QByteArray encrypted = proto.encryptByteArray(plaintext, cipher_key, BEEBEEP_PROTO_VERSION);
    QVERIFY(!encrypted.isEmpty());
    QVERIFY(encrypted != plaintext); // Must be different from original

    QByteArray decrypted = proto.decryptByteArray(encrypted, cipher_key, BEEBEEP_PROTO_VERSION);
    QCOMPARE(decrypted, plaintext);
    QCOMPARE(QString::fromUtf8(decrypted), original_text);
}

void TestEcdh::cleanupTestCase()
{
    Protocol::close();
}

// Standalone test function
int test_ecdh()
{
    TestEcdh tc;
    return QTest::qExec(&tc);
}

#include "test_ecdh.moc"
