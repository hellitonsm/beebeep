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
#include "FileInfo.h"

class TestFileInfo : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void testDefaultConstructor();
    void testParameterizedConstructor();
    void testCopyConstructor();
    void testSetGetName();
    void testSetGetSize();
    void testSetGetSuffix();
    void testSetGetPath();
    void testSetGetFileHash();
    void testTransferType();
    void testIsValid();
    void testSetIsFolder();
    void testSetGetId();
    void testContentType();
    void cleanupTestCase();
};

void TestFileInfo::initTestCase() {}

void TestFileInfo::testDefaultConstructor()
{
    FileInfo fi;
    QVERIFY(!fi.isValid());
    QVERIFY(!fi.isDownload());
    QCOMPARE(fi.id(), (VNumber)ID_INVALID);
    QVERIFY(fi.name().isEmpty());
    QCOMPARE(fi.size(), (FileSizeType)0);
}

void TestFileInfo::testParameterizedConstructor()
{
    FileInfo fi(42, FileInfo::Upload);
    QVERIFY(fi.isValid());
    QCOMPARE(fi.id(), (VNumber)42);
    QCOMPARE(fi.transferType(), FileInfo::Upload);
    QVERIFY(!fi.isDownload());

    FileInfo fi2(99, FileInfo::Download);
    QCOMPARE(fi2.id(), (VNumber)99);
    QVERIFY(fi2.isDownload());
}

void TestFileInfo::testCopyConstructor()
{
    FileInfo fi1(100, FileInfo::Upload);
    fi1.setName("report.pdf");
    fi1.setSize(2048);

    FileInfo fi2(fi1);
    QCOMPARE(fi2.id(), (VNumber)100);
    QCOMPARE(fi2.name(), QString("report.pdf"));
    QCOMPARE(fi2.size(), (FileSizeType)2048);
}

void TestFileInfo::testSetGetName()
{
    FileInfo fi(1, FileInfo::Upload);
    fi.setName("document.txt");
    QCOMPARE(fi.name(), QString("document.txt"));
}

void TestFileInfo::testSetGetSize()
{
    FileInfo fi(1, FileInfo::Upload);
    fi.setSize(1048576);
    QCOMPARE(fi.size(), (FileSizeType)1048576);

    fi.setSize(-1);
    QCOMPARE(fi.size(), (FileSizeType)0); // negative becomes 0
}

void TestFileInfo::testSetGetSuffix()
{
    FileInfo fi(1, FileInfo::Upload);
    fi.setSuffix("PDF");
    QCOMPARE(fi.suffix(), QString("pdf")); // stored lowercased

    fi.setSuffix("JPG");
    QCOMPARE(fi.suffix(), QString("jpg"));
}

void TestFileInfo::testSetGetPath()
{
    FileInfo fi(1, FileInfo::Upload);
    fi.setPath("/home/user/documents/file.txt");
    QCOMPARE(fi.path(), QString("/home/user/documents/file.txt"));
}

void TestFileInfo::testSetGetFileHash()
{
    FileInfo fi(1, FileInfo::Upload);
    fi.setFileHash("abc123def456");
    QCOMPARE(fi.fileHash(), QString("abc123def456"));
}

void TestFileInfo::testTransferType()
{
    FileInfo fi_upload(1, FileInfo::Upload);
    QCOMPARE(fi_upload.transferType(), FileInfo::Upload);
    QVERIFY(!fi_upload.isDownload());

    FileInfo fi_download(2, FileInfo::Download);
    QCOMPARE(fi_download.transferType(), FileInfo::Download);
    QVERIFY(fi_download.isDownload());

    fi_upload.setTransferType(FileInfo::Download);
    QVERIFY(fi_upload.isDownload());
}

void TestFileInfo::testIsValid()
{
    FileInfo fi1;
    QVERIFY(!fi1.isValid());

    FileInfo fi2(1, FileInfo::Upload);
    fi2.setName("valid.txt");
    QVERIFY(fi2.isValid());
}

void TestFileInfo::testSetIsFolder()
{
    FileInfo fi(1, FileInfo::Upload);
    QVERIFY(!fi.isFolder());
    fi.setIsFolder(true);
    QVERIFY(fi.isFolder());
}

void TestFileInfo::testSetGetId()
{
    FileInfo fi(1, FileInfo::Upload);
    fi.setId(999);
    QCOMPARE(fi.id(), (VNumber)999);
}

void TestFileInfo::testContentType()
{
    FileInfo fi(1, FileInfo::Upload);
    QCOMPARE(fi.contentType(), FileInfo::File);
    QVERIFY(!fi.isVoiceMessage());

    fi.setContentType(FileInfo::VoiceMessage);
    QCOMPARE(fi.contentType(), FileInfo::VoiceMessage);
    QVERIFY(fi.isVoiceMessage());
}

void TestFileInfo::cleanupTestCase() {}

// Standalone test function
int test_fileinfo()
{
    TestFileInfo tc;
    return QTest::qExec(&tc);
}

#include "test_fileinfo.moc"
