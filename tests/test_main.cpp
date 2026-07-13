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

#include <QCoreApplication>
#include <QDebug>

// Test object declarations (defined in individual test files)
int test_networkaddress();
int test_message();
int test_user();
int test_fileinfo();
int test_datestamp();

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    int status = 0;

    // Run each test suite sequentially
    status |= test_networkaddress();
    status |= test_message();
    status |= test_user();
    status |= test_fileinfo();
    status |= test_datestamp();

    if (status == 0)
        qDebug() << "\n=== All tests passed! ===";
    else
        qDebug() << "\n=== Some tests FAILED (" << status << ") ===";

    return status;
}
