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
        ./build/tb_adder
        ;;
    parametrized)
        echo "Running PARAMETRIZED Multi-Width Adder Testbench..."
        echo "======================================================================"
        ./build/tb_parametrized_adder
        ;;
    all)
        echo "Running ALL Testbenches..."
        echo "======================================================================"
        echo ""
        echo ">>> Original Adder Test"
        ./build/tb_adder
        echo ""
        echo ">>> Parametrized Adder Test"
        ./build/tb_parametrized_adder
        ;;
    *)
        echo "Invalid option: $TEST_TARGET"
        echo "Usage: $0 [original|parametrized|all]"
        exit 1
        ;;
esac

echo ""
echo "======================================================================"
echo "Test execution completed!"
echo "======================================================================"