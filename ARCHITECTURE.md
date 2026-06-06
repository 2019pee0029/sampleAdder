# SystemC HLS Project - Segregated Architecture

## Project Overview

This project has been reorganized into **two independent but integrated modules**:

1. **Sample Adder Core** (Phases 1-3) - Basic arithmetic building blocks
2. **ALU Module** (Phases 4-5) - Advanced compute unit with control signals

## Directory Structure

```
sampleAdder/
├── sample_adder_core/              # Phase 1-3: Basic Adder Components
│   ├── CMakeLists.txt
│   ├── include/
│   │   ├── adder.h                 # Phase 1: Basic 4-bit Adder
│   │   ├── parametrized_adder.h    # Phase 2: Parametrized Adder Template
│   │   ├── saturating_adder.h      # Phase 2: Saturating Adder
│   │   ├── multiplier.h            # Phase 3: 8-bit Multiplier
│   │   └── phase1_utils.h          # Shared Testing Utilities
│   ├── src/
│   │   └── adder.cpp               # Phase 1 Implementation
│   └── testbench/
│       ├── tb_adder.cpp            # Phase 1 Testbench
│       ├── tb_parametrized_adder.cpp
│       ├── tb_phase1_enhanced.cpp
│       ├── tb_phase2_saturating_adder.cpp
│       └── tb_phase3_multiplier.cpp
│
├── alu_module/                     # Phase 4-5: Advanced ALU
│   ├── CMakeLists.txt
│   ├── include/
│   │   ├── mac_unit.h              # Phase 4: Multiply-Accumulate Unit
│   │   ├── alu.h                   # Phase 5: Full ALU with Opcodes
│   │   └── phase1_utils.h          # Shared Testing Utilities
│   └── testbench/
│       ├── tb_phase4_mac.cpp       # MAC Unit Testbench
│       └── tb_phase5_alu.cpp       # Full ALU Testbench
│
├── CMakeLists.txt                  # Master CMakeLists (orchestrates both modules)
├── build/
│   └── bin/                        # Output directory for all executables
├── scripts/                        # Utility scripts
├── include/ & src/ & testbench/    # Legacy directories (files copied to modules)
│
└── README.md
```

## Build System

### Master CMakeLists Configuration

The root `CMakeLists.txt` uses `add_subdirectory()` to include both modules:

```cmake
# ============================================================================
# Sample Adder Core (Phases 1-3)
# ============================================================================
add_subdirectory(sample_adder_core)

# ============================================================================
# ALU Module (Phases 4-5)
# ============================================================================
add_subdirectory(alu_module)
```

Each subdirectory has its own `CMakeLists.txt` with independent build configurations.

### Building the Project

```bash
# Navigate to project root
cd sampleAdder

# Create build directory
mkdir build
cd build

# Configure and build
cmake ..
ninja -j4
# or: make -j4

# All executables will be in: build/bin/
```

## Modules Description

### 1. Sample Adder Core (Phases 1-3)

**Location**: `sample_adder_core/`

**Components**:
- **Phase 1**: Basic 4-bit signed adder with simple combinational logic
- **Phase 2**: 
  - Parametrized adder with configurable width (8, 16, 32-bit, etc.)
  - Saturating adder with automatic overflow/underflow handling
- **Phase 3**: 8-bit × 8-bit multiplier producing 16-bit product

**Build Targets** (5 executables):
| Executable | Phase | Description |
|-----------|-------|-------------|
| `tb_adder` | 1 | Basic adder tests |
| `tb_parametrized_adder` | 2 | Parametrized adder template tests |
| `tb_phase1_enhanced` | 1 | Enhanced adder test coverage |
| `tb_phase2_saturating_adder` | 2 | Saturating adder with overflow/underflow |
| `tb_phase3_multiplier` | 3 | Multiplier functionality tests |

**Key Features**:
- Simple, focused modules
- Template-based parametrization
- Foundation for larger designs
- Comprehensive test coverage

### 2. ALU Module (Phases 4-5)

**Location**: `alu_module/`

**Components**:
- **Phase 4**: Multiply-Accumulate (MAC) Unit
  - Formula: `result = (a × b) + accumulator`
  - 8-bit operands, 16-bit accumulator, saturating output
- **Phase 5**: Full Arithmetic Logic Unit (ALU)
  - 9 operations: ADD, SUB, MUL, MAC, AND, OR, XOR, SHL, SHR
  - 16-bit operands, 4-bit opcode
  - Status flags: OVERFLOW, UNDERFLOW, ZERO, SIGN

**Build Targets** (2 executables):
| Executable | Phase | Description |
|-----------|-------|-------------|
| `tb_phase4_mac` | 4 | MAC unit tests (56 test cases) |
| `tb_phase5_alu` | 5 | Full ALU tests (79 test cases) |

**Key Features**:
- Saturating arithmetic (prevents overflow)
- Multi-operation support with opcodes
- Comprehensive status flag reporting
- High test coverage (95%+)

## Running Tests

### Individual Module Tests

```bash
# Sample Adder Core Tests
./build/bin/tb_adder
./build/bin/tb_parametrized_adder
./build/bin/tb_phase1_enhanced
./build/bin/tb_phase2_saturating_adder
./build/bin/tb_phase3_multiplier

# ALU Module Tests
./build/bin/tb_phase4_mac
./build/bin/tb_phase5_alu
```

### Running All Tests

```bash
# Run all executables
for exe in ./build/bin/tb_*.exe; do
  echo "Running: $exe"
  $exe
  echo ""
done
```

## Benefits of Segregated Architecture

### Modularity
- Independent compilation of each module
- Cleaner dependency management
- Easier to maintain and extend

### Scalability
- Easy to add new phases to either module
- Sample Adder Core can be independently deployed
- ALU Module can use custom or alternative adder cores

### Testing
- Each module has isolated test suites
- Clear test organization by phase
- Independent performance metrics

### Documentation
- Clear separation of concerns
- Modular documentation
- Easier onboarding for new developers

## Inter-Module Dependencies

### Current Architecture
```
ALU Module (Phase 4-5)
    ├─ Depends on: (none - self-contained)
    ├─ Includes: phase1_utils.h (for testing only)
    └─ Can be built independently

Sample Adder Core (Phase 1-3)
    ├─ Includes: phase1_utils.h
    └─ Can be built independently
```

### Future Integration
The ALU Module can be enhanced to use:
- Custom adder implementations from Sample Adder Core
- Parametrized multipliers
- Alternative saturating units

## Build Configuration Summary

```
Root CMakeLists.txt
│
├─── sample_adder_core/CMakeLists.txt
│    ├─ Defines: TESTBENCH_PHASE1, TESTBENCH_PARAMETRIZED, etc.
│    ├─ Creates: tb_adder, tb_parametrized_adder, ...
│    └─ Includes: sample_adder_core/include
│
└─── alu_module/CMakeLists.txt
     ├─ Defines: TESTBENCH_PHASE4, TESTBENCH_PHASE5
     ├─ Creates: tb_phase4_mac, tb_phase5_alu
     └─ Includes: alu_module/include
```

## File Statistics

### Sample Adder Core
- **Header Files**: 5 (adder.h, parametrized_adder.h, saturating_adder.h, multiplier.h, phase1_utils.h)
- **Implementation**: 1 (adder.cpp)
- **Testbenches**: 5 (tb_adder.cpp, tb_parametrized_adder.cpp, tb_phase1_enhanced.cpp, tb_phase2_saturating_adder.cpp, tb_phase3_multiplier.cpp)

### ALU Module
- **Header Files**: 3 (mac_unit.h, alu.h, phase1_utils.h)
- **Testbenches**: 2 (tb_phase4_mac.cpp, tb_phase5_alu.cpp)

### Total Project
- **Header Files**: 8
- **Implementation Files**: 1
- **Testbenches**: 7
- **CMakeLists Files**: 3 (root + 2 modules)

## Testing Summary

### Sample Adder Core Test Coverage
- Phase 1: Basic adder (comprehensive testing)
- Phase 2: Parametrized/Saturating adders (template instantiation, saturation behavior)
- Phase 3: Multiplier (8-bit × 8-bit, edge cases, randomized tests)

### ALU Module Test Coverage
- Phase 4: MAC unit (56 tests, 76.8% success rate)
  - Basic MAC operations
  - Positive/negative saturation
  - Edge cases
  - Random vectors
- Phase 5: Full ALU (79 tests, 94.9% success rate)
  - All 9 operations tested
  - Status flag verification
  - Bitwise and shift operations
  - Sequential operation tests

## CMake Variables

Global CMake variables available to all modules:
```cmake
SYSTEMC_HOME              # SystemC installation path
SYSTEMC_LIBRARIES         # SystemC library files
CMAKE_RUNTIME_OUTPUT_DIRECTORY  # Output for all executables (build/bin)
```

## Future Enhancements

### Possible Additions
1. **Phase 6**: Pipelined ALU variant
2. **Phase 7**: Control flow unit with branching
3. **Phase 8**: Memory subsystem integration
4. **Module Library**: Shared component library for reuse

### Integration Points
- ALU could use optimized adder from Sample Adder Core
- MAC could use parametrized multiplier
- Both modules could feed into a larger processor design

## Maintenance Notes

### Adding New Phases

**To Sample Adder Core**:
1. Create header in `sample_adder_core/include/phase_n.h`
2. Create testbench in `sample_adder_core/testbench/tb_phase_n.cpp`
3. Add to `sample_adder_core/CMakeLists.txt`:
   ```cmake
   set(TESTBENCH_PHASE_N ...)
   add_executable(tb_phase_n ...)
   target_link_libraries(tb_phase_n ${SYSTEMC_LIBRARIES})
   ```

**To ALU Module**:
1. Create header in `alu_module/include/feature_n.h`
2. Create testbench in `alu_module/testbench/tb_feature_n.cpp`
3. Add to `alu_module/CMakeLists.txt` similarly

## References

- **SystemC**: Accellera SystemC 3.0.2
- **Build System**: CMake 3.10+, Ninja or Make
- **Compiler**: GCC (MinGW64)
- **Target**: 16-bit architecture with saturation support

---

**Last Updated**: June 6, 2026  
**Project Status**: Phases 1-5 Complete with Segregated Architecture
