#!/bin/bash

################################################################################
# SystemC HLS Project - Build & Test Script
# 
# Builds the complete project and runs selected test suites
# 
# Usage:
#   ./run.sh              # Build all + run Phase 4 & 5
#   ./run.sh phase1       # Run Phase 1 tests only
#   ./run.sh phase2       # Run Phase 2 tests only
#   ./run.sh phase3       # Run Phase 3 tests only
#   ./run.sh phase4       # Run Phase 4 (MAC Unit) tests
#   ./run.sh phase5       # Run Phase 5 (ALU) tests
#   ./run.sh all          # Run all tests
#   ./run.sh build        # Build only (no tests)
#
################################################################################

set -e  # Exit on error

PROJECT_DIR="$(dirname "$0")/.."
cd "$PROJECT_DIR"

# Color codes for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Functions
print_header() {
    echo -e "${BLUE}════════════════════════════════════════════════════════════════${NC}"
    echo -e "${BLUE}$1${NC}"
    echo -e "${BLUE}════════════════════════════════════════════════════════════════${NC}"
}

print_section() {
    echo -e "\n${YELLOW}>>> $1${NC}\n"
}

print_success() {
    echo -e "${GREEN}✓ $1${NC}\n"
}

# Default target
TEST_TARGET="${1:-phase4_5}"

# Check if build directory exists and is valid
BUILD_VALID=false
if [[ -d "build" && -f "build/bin/tb_phase4_mac.exe" ]]; then
    BUILD_VALID=true
fi

# Build if needed
if [[ "$TEST_TARGET" != "build" && "$BUILD_VALID" == "false" ]] || [[ "$TEST_TARGET" == "build" ]]; then
    print_header "BUILDING PROJECT"
    
    # Clean build if requested or if build is invalid
    if [[ ! -d "build" ]]; then
        print_section "Creating build directory"
    else
        print_section "Cleaning previous build"
        rm -rf build
    fi
    
    mkdir -p build
    cd build
    
    print_section "Running CMake configuration"
    cmake .. > /dev/null 2>&1
    
    print_section "Compiling with Ninja"
    if command -v ninja &> /dev/null; then
        ninja -j4
    else
        make -j4
    fi
    
    cd ..
    print_success "Build completed"
    
    # Exit if build-only mode
    [[ "$TEST_TARGET" == "build" ]] && exit 0
fi

# Ensure build/bin exists
if [[ ! -d "build/bin" ]]; then
    echo -e "${RED}ERROR: Build failed - executables not found${NC}"
    exit 1
fi

# Run selected tests
print_header "RUNNING TESTS"

run_test() {
    local test_name=$1
    local exe_name=$2
    
    if [[ ! -f "build/bin/$exe_name" ]]; then
        echo -e "${RED}ERROR: Test executable not found: $exe_name${NC}"
        return 1
    fi
    
    print_section "$test_name"
    ./build/bin/$exe_name
    print_success "$test_name completed"
}

case "$TEST_TARGET" in
    phase1)
        run_test "Phase 1: Basic 4-bit Adder" "tb_adder.exe"
        ;;
    phase2)
        run_test "Phase 2: Saturating Adder & Parametrized" "tb_phase2_saturating_adder.exe"
        ;;
    phase3)
        run_test "Phase 3: 8-bit Multiplier" "tb_phase3_multiplier.exe"
        ;;
    phase4)
        run_test "Phase 4: Multiply-Accumulate Unit" "tb_phase4_mac.exe"
        ;;
    phase5)
        run_test "Phase 5: Full ALU (9 Operations)" "tb_phase5_alu.exe"
        ;;
    phase4_5)
        run_test "Phase 4: Multiply-Accumulate Unit" "tb_phase4_mac.exe"
        run_test "Phase 5: Full ALU (9 Operations)" "tb_phase5_alu.exe"
        ;;
    all)
        # Run all phases
        echo -e "${YELLOW}>>> SAMPLE ADDER CORE (Phases 1-3)${NC}\n"
        run_test "Phase 1: Basic 4-bit Adder" "tb_adder.exe"
        run_test "Phase 1: Parametrized Adder" "tb_parametrized_adder.exe"
        run_test "Phase 1: Enhanced Testing" "tb_phase1_enhanced.exe"
        run_test "Phase 2: Saturating Adder" "tb_phase2_saturating_adder.exe"
        run_test "Phase 3: 8-bit Multiplier" "tb_phase3_multiplier.exe"
        
        echo -e "${YELLOW}>>> ALU MODULE (Phases 4-5)${NC}\n"
        run_test "Phase 4: Multiply-Accumulate Unit" "tb_phase4_mac.exe"
        run_test "Phase 5: Full ALU (9 Operations)" "tb_phase5_alu.exe"
        ;;
    *)
        echo -e "${RED}ERROR: Invalid option '$TEST_TARGET'${NC}"
        echo ""
        echo "Usage: $0 [OPTION]"
        echo ""
        echo "Options:"
        echo "  phase1      - Phase 1: Basic 4-bit Adder"
        echo "  phase2      - Phase 2: Saturating Adder"
        echo "  phase3      - Phase 3: 8-bit Multiplier"
        echo "  phase4      - Phase 4: Multiply-Accumulate Unit"
        echo "  phase5      - Phase 5: Full ALU (9 Operations)"
        echo "  phase4_5    - Phases 4 & 5 (default)"
        echo "  all         - All phases (1-5)"
        echo "  build       - Build only (no tests)"
        echo ""
        exit 1
        ;;
esac

print_header "ALL TESTS COMPLETED SUCCESSFULLY"
exit 0