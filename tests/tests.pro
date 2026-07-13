####################################################################
#
# BeeBEEP Tests
# Copyright (C) 2010-2023 Marco Mastroddi
#
# Headless unit/integration tests for the core module.
# Tests data classes (NetworkAddress, Message, User, Chat, etc.)
# which have minimal dependencies.
#
# Protocol tests are separate (requires linking full app).
#
####################################################################

QT += core network testlib gui widgets multimedia printsupport
CONFIG += qt console warn_on depend_includepath testcase
CONFIG -= app_bundle

TEMPLATE = app
TARGET = beebeep_tests

SRC_ROOT = $$PWD/../src

INCLUDEPATH += \
    $$SRC_ROOT \
    $$SRC_ROOT/core

DEPENDPATH += $$INCLUDEPATH

# Core data classes (no GUI dependencies)
HEADERS += \
    $$SRC_ROOT/core/Config.h \
    $$SRC_ROOT/core/Message.h \
    $$SRC_ROOT/core/NetworkAddress.h \
    $$SRC_ROOT/core/User.h \
    $$SRC_ROOT/core/UserRecord.h \
    $$SRC_ROOT/core/UserStatusRecord.h \
    $$SRC_ROOT/core/VCard.h \
    $$SRC_ROOT/core/Group.h \
    $$SRC_ROOT/core/Chat.h \
    $$SRC_ROOT/core/ChatMessage.h \
    $$SRC_ROOT/core/ChatMessageData.h \
    $$SRC_ROOT/core/ChatRecord.h \
    $$SRC_ROOT/core/FileInfo.h \
    $$SRC_ROOT/core/Version.h

SOURCES += \
    $$SRC_ROOT/core/Message.cpp \
    $$SRC_ROOT/core/NetworkAddress.cpp \
    $$SRC_ROOT/core/User.cpp \
    $$SRC_ROOT/core/UserRecord.cpp \
    $$SRC_ROOT/core/UserStatusRecord.cpp \
    $$SRC_ROOT/core/VCard.cpp \
    $$SRC_ROOT/core/Group.cpp \
    $$SRC_ROOT/core/FileInfo.cpp

# Test sources
SOURCES += \
    $$PWD/test_main.cpp \
    $$PWD/test_networkaddress.cpp \
    $$PWD/test_message.cpp \
    $$PWD/test_user.cpp \
    $$PWD/test_fileinfo.cpp \
    $$PWD/test_datestamp.cpp

DESTDIR = $$PWD/build
OBJECTS_DIR = $$PWD/build/.obj
MOC_DIR = $$PWD/build/.moc
RCC_DIR = $$PWD/build/.rcc
