#!/bin/bash
#
# BeeBEEP Tests Runner
# Compiles and runs headless core tests.
#

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"
BUILD_DIR="$SCRIPT_DIR/build"

echo "=== BeeBEEP Core Tests ==="
echo "Project dir: $PROJECT_DIR"
echo "Build dir:   $BUILD_DIR"
echo ""

# Create build directory
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

# Configure with qmake
echo "[1/3] Configuring with qmake..."
if ! qmake "$SCRIPT_DIR/tests.pro" 2>&1; then
    # Try qt5 prefix
    if command -v qmake-qt5 &> /dev/null; then
        qmake-qt5 "$SCRIPT_DIR/tests.pro" 2>&1
    elif command -v qtchooser &> /dev/null; then
        qtchooser -run-tool=qmake -qt=5 "$SCRIPT_DIR/tests.pro" 2>&1
    else
        echo "ERROR: qmake not found. Install qt5-qmake or qttools5-dev-tools."
        exit 1
    fi
fi

# Compile
echo "[2/3] Compiling..."
NJS=$(nproc 2>/dev/null || echo 2)
make -j$NJS 2>&1

echo ""
echo "[3/3] Running tests..."
echo "----------------------------------------"
./beebeep_tests
TEST_STATUS=$?
echo "----------------------------------------"

if [ $TEST_STATUS -eq 0 ]; then
    echo ""
    echo "=== All tests passed! ==="
else
    echo ""
    echo "=== Some tests FAILED (exit code: $TEST_STATUS) ==="
fi

exit $TEST_STATUS
