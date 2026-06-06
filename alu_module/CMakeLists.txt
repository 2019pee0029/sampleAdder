cmake_minimum_required(VERSION 3.10)

# ============================================================================
# ALU Module - Phases 4, 5
# ============================================================================
# Phase 4: Multiply-Accumulate (MAC) Unit
# Phase 5: Full Arithmetic Logic Unit (ALU) with control signals
# ============================================================================

project(ALUModule)

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
include_directories(${SYSTEMC_HOME}/include)

# Phase 4 - MAC Unit
set(TESTBENCH_PHASE4
    ${CMAKE_CURRENT_SOURCE_DIR}/testbench/tb_phase4_mac.cpp
)

# Phase 5 - Full ALU
set(TESTBENCH_PHASE5
    ${CMAKE_CURRENT_SOURCE_DIR}/testbench/tb_phase5_alu.cpp
)

# ============================================================================
# Build Executables
# ============================================================================

# Phase 4 MAC Unit Testbench
add_executable(tb_phase4_mac ${TESTBENCH_PHASE4})
target_link_libraries(tb_phase4_mac ${SYSTEMC_LIBRARIES})

# Phase 5 Full ALU Testbench
add_executable(tb_phase5_alu ${TESTBENCH_PHASE5})
target_link_libraries(tb_phase5_alu ${SYSTEMC_LIBRARIES})

message(STATUS "ALU Module (Phases 4-5) - Build targets configured")
