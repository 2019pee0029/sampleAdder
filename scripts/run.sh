#!/bin/bash

# Navigate to the project directory
cd "$(dirname "$0")/.."

# Create build directory if it doesn't exist
mkdir -p build

# Navigate to the build directory
cd build

# Run CMake to configure the project
cmake ..

# Build the project
make

# Execute the simulation
./testbench/tb_adder