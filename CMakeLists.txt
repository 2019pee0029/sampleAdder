cmake_minimum_required(VERSION 3.10)

# ============================================================================
# SystemC HLS Project - Master CMakeLists
# ============================================================================
# Organized structure with separated modules:
#   - sample_adder_core/ : Phases 1-3 (Basic Adder, Parametrized, Multiplier)
#   - alu_module/       : Phases 4-5 (MAC Unit, Full ALU)
# ============================================================================

project(SystemC_HLS_Project)

# Set build output directory
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# ============================================================================
# SystemC Configuration
# ============================================================================

# Set SYSTEMC_HOME path as per local installation
set(SYSTEMC_HOME "C:/msys64/usr/local/systemc")
set(ENV{SYSTEMC_HOME} ${SYSTEMC_HOME})

# Define SystemC libraries
set(SYSTEMC_LIBRARIES ${SYSTEMC_HOME}/lib/libsystemc.a)

message(STATUS "SystemC installation: ${SYSTEMC_HOME}")
message(STATUS "Build output directory: ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")

# ============================================================================
# Add Subdirectories
# ============================================================================

# Sample Adder Core (Phases 1-3)
add_subdirectory(sample_adder_core)

# ALU Module (Phases 4-5)
add_subdirectory(alu_module)

# ============================================================================
# Summary
# ============================================================================

message(STATUS "")
message(STATUS "============================================================")
message(STATUS "SystemC HLS Project Configuration Complete")
message(STATUS "============================================================")
message(STATUS "")
message(STATUS "MODULE: Sample Adder Core (Phases 1-3)")
message(STATUS "  Location: sample_adder_core/")
message(STATUS "  Targets:  tb_adder")
message(STATUS "            tb_parametrized_adder")
message(STATUS "            tb_phase1_enhanced")
message(STATUS "            tb_phase2_saturating_adder")
message(STATUS "            tb_phase3_multiplier")
message(STATUS "")
message(STATUS "MODULE: ALU (Phases 4-5)")
message(STATUS "  Location: alu_module/")
message(STATUS "  Targets:  tb_phase4_mac")
message(STATUS "            tb_phase5_alu")
message(STATUS "")
message(STATUS "To build:")
message(STATUS "  cd build")
message(STATUS "  cmake ..")
message(STATUS "  make -j4")
message(STATUS "")
message(STATUS "To run individual tests:")
message(STATUS "  ./bin/tb_adder")
message(STATUS "  ./bin/tb_phase4_mac")
message(STATUS "  ./bin/tb_phase5_alu")
message(STATUS "============================================================")
message(STATUS "")
