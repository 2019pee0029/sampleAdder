#!/bin/bash

# Build and run SystemC HLS Adder Project
# Usage: ./run.sh [original|parametrized|all]

PROJECT_DIR="$(dirname "$0")/.."
cd "$PROJECT_DIR"

# Default to running parametrized (more comprehensive)
TEST_TARGET="${1:-parametrized}"

# Remove and recreate build directory for clean build
rm -rf build
mkdir -p build

# Configure and build using modern CMake syntax
cmake -S . -B build
cmake --build build

# Run the selected testbench(es)
echo ""
echo "======================================================================"

case "$TEST_TARGET" in
    original)
        echo "Running ORIGINAL 4-bit Adder Testbench..."
        echo "======================================================================"
        ./bin/tb_adder.exe
        ;;
    parametrized)
        echo "Running PARAMETRIZED Multi-Width Adder Testbench..."
        echo "======================================================================"
        ./bin/tb_parametrized_adder.exe
        ;;
    phase1)
        echo "Running PHASE 1: ENHANCED TESTING..."
        echo "======================================================================"
        ./bin/tb_phase1_enhanced.exe
        ;;
    all)
        echo "Running ALL Testbenches..."
        echo "======================================================================"
        echo ""
        echo ">>> Original Adder Test"
        ./bin/tb_adder.exe
        echo ""
        echo ">>> Parametrized Adder Test"
        ./bin/tb_parametrized_adder.exe
        echo ""
        echo ">>> Phase 1 Enhanced Testing"
        ./bin/tb_phase1_enhanced.exe
        ;;
    *)
        echo "Invalid option: $TEST_TARGET"
        echo "Usage: $0 [original|parametrized|phase1|all]"
        exit 1
        ;;
esac

echo ""
echo "======================================================================"
echo "Test execution completed!"
echo "======================================================================"