cmake_minimum_required(VERSION 3.10)

# Set the project name
project(SystemC_HLS_Project)

# Set build output directory
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Set SYSTEMC_HOME path as per local installation
set(SYSTEMC_HOME "C:/msys64/usr/local/systemc")
set(ENV{SYSTEMC_HOME} ${SYSTEMC_HOME})

# Include directories
include_directories(include ${SYSTEMC_HOME}/include)

# Define SystemC libraries
set(SYSTEMC_LIBRARIES ${SYSTEMC_HOME}/lib/libsystemc.a)

# Source files
set(SOURCES
    src/adder.cpp
)

# Testbench files
set(TESTBENCH
    testbench/tb_adder.cpp
    src/adder.cpp
)

# Parametrized adder testbench files (template-based, header-only)
set(TESTBENCH_PARAMETRIZED
    testbench/tb_parametrized_adder.cpp
)

# Phase 1 Enhanced Testing testbench
set(TESTBENCH_PHASE1
    testbench/tb_phase1_enhanced.cpp
)

# Create the testbench executable (the main target)
add_executable(tb_adder ${TESTBENCH})

# Link the SystemC library for the testbench
target_link_libraries(tb_adder ${SYSTEMC_LIBRARIES})

# Create the parametrized adder testbench executable
add_executable(tb_parametrized_adder ${TESTBENCH_PARAMETRIZED})

# Link the SystemC library for the parametrized testbench
target_link_libraries(tb_parametrized_adder ${SYSTEMC_LIBRARIES})

# Create the Phase 1 enhanced testbench executable
add_executable(tb_phase1_enhanced ${TESTBENCH_PHASE1})

# Link the SystemC library for Phase 1 testbench
target_link_libraries(tb_phase1_enhanced ${SYSTEMC_LIBRARIES})