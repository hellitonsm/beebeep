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
#include <QDebug>

/*
 * Protocol/ECDH/Encryption tests require linking against Protocol.cpp,
 * which depends on Settings, ColorManager, EmoticonManager, BeeUtils,
 * and other modules. These are compiled as part of the full app build.
 *
 * To build protocol tests:
 *   cd tests && qmake tests_full.pro (uses pre-built core library)
 *
 * For now, basic data-model tests are in the other test files.
 */

// Standalone test function (placeholder)
int test_protocol_stub()
{
    qDebug() << "Protocol tests: skipped (needs full app build)";
    qDebug() << "Run 'cd tests && qmake && make' for basic tests";
    return 0;
}

// Not a QtTest class - no Q_OBJECT or .moc needed
