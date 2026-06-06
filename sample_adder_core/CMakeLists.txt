cmake_minimum_required(VERSION 3.10)

# ============================================================================
# Sample Adder Core Module - Phases 1, 2, 3
# ============================================================================
# Phase 1: Basic 4-bit adder
# Phase 2: Parametrized adder + Saturating adder  
# Phase 3: 8-bit multiplier
# ============================================================================

project(SampleAdderCore)

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
include_directories(${SYSTEMC_HOME}/include)

# Phase 1 - Basic Adder
set(TESTBENCH_PHASE1
    ${CMAKE_CURRENT_SOURCE_DIR}/testbench/tb_adder.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/adder.cpp
)

# Parametrized Adder (template-based, header-only)
set(TESTBENCH_PARAMETRIZED
    ${CMAKE_CURRENT_SOURCE_DIR}/testbench/tb_parametrized_adder.cpp
)

# Phase 1 Enhanced Testing
set(TESTBENCH_PHASE1_ENHANCED
    ${CMAKE_CURRENT_SOURCE_DIR}/testbench/tb_phase1_enhanced.cpp
)

# Phase 2 - Saturating Adder
set(TESTBENCH_PHASE2
    ${CMAKE_CURRENT_SOURCE_DIR}/testbench/tb_phase2_saturating_adder.cpp
)

# Phase 3 - Multiplier
set(TESTBENCH_PHASE3
    ${CMAKE_CURRENT_SOURCE_DIR}/testbench/tb_phase3_multiplier.cpp
)

# ============================================================================
# Build Executables
# ============================================================================

# Basic Adder Testbench
add_executable(tb_adder ${TESTBENCH_PHASE1})
target_link_libraries(tb_adder ${SYSTEMC_LIBRARIES})

# Parametrized Adder Testbench
add_executable(tb_parametrized_adder ${TESTBENCH_PARAMETRIZED})
target_link_libraries(tb_parametrized_adder ${SYSTEMC_LIBRARIES})

# Phase 1 Enhanced Testbench
add_executable(tb_phase1_enhanced ${TESTBENCH_PHASE1_ENHANCED})
target_link_libraries(tb_phase1_enhanced ${SYSTEMC_LIBRARIES})

# Phase 2 Saturating Adder Testbench
add_executable(tb_phase2_saturating_adder ${TESTBENCH_PHASE2})
target_link_libraries(tb_phase2_saturating_adder ${SYSTEMC_LIBRARIES})

# Phase 3 Multiplier Testbench
add_executable(tb_phase3_multiplier ${TESTBENCH_PHASE3})
target_link_libraries(tb_phase3_multiplier ${SYSTEMC_LIBRARIES})

message(STATUS "Sample Adder Core (Phases 1-3) - Build targets configured")
