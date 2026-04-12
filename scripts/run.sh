#!/bin/bash

# Navigate to the project directory
PROJECT_DIR="$(dirname "$0")/.."
cd "$PROJECT_DIR"

# Remove and recreate build directory for clean build
rm -rf build
mkdir -p build

# Configure and build using modern CMake syntax
cmake -S . -B build
cmake --build build

# Execute the simulation
./build/tb_adder

# Alternatively, if you want to use the old method:
# cd build
# cmake -G "Unix Makefiles" ..
# make
# ./tb_adder