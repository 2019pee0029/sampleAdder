# Quick Reference - Segregated Architecture

## Directory Layout at a Glance

```
sample_adder_core/          ← Phases 1-3 (Adder, Parametrized, Multiplier)
├── include/               ← 5 header files
├── src/                   ← Implementation files
├── testbench/             ← 5 test programs
└── CMakeLists.txt         ← Module build config

alu_module/                 ← Phases 4-5 (MAC Unit, Full ALU)
├── include/               ← 3 header files
├── testbench/             ← 2 test programs
└── CMakeLists.txt         ← Module build config

CMakeLists.txt             ← Master build orchestrator
```

## Build Commands

```bash
# Quick rebuild
cd sampleAdder/build && ninja -j4

# Full clean rebuild
cd sampleAdder && rm -rf build && mkdir build && cd build && cmake .. && ninja

# View build summary
cmake -L
```

## Test Executables

### Sample Adder Core (5 tests)
```bash
./bin/tb_adder                    # Phase 1: Basic adder
./bin/tb_parametrized_adder       # Phase 2: Template
./bin/tb_phase1_enhanced          # Phase 1: Extended coverage
./bin/tb_phase2_saturating_adder  # Phase 2: Saturating
./bin/tb_phase3_multiplier        # Phase 3: 8×8→16
```

### ALU Module (2 tests)
```bash
./bin/tb_phase4_mac               # Phase 4: (a×b)+acc
./bin/tb_phase5_alu               # Phase 5: 9 operations
```

## Adding New Phase

### Add to Sample Adder Core:
```
1. sample_adder_core/include/phase_X.h
2. sample_adder_core/testbench/tb_phase_X.cpp
3. Update: sample_adder_core/CMakeLists.txt
```

### Add to ALU Module:
```
1. alu_module/include/feature_X.h
2. alu_module/testbench/tb_feature_X.cpp
3. Update: alu_module/CMakeLists.txt
```

## Key Features by Module

### Sample Adder Core
- ✓ 4-bit basic adder
- ✓ Parametrized template (N-bit)
- ✓ Saturating arithmetic
- ✓ 8-bit multiplier

### ALU Module
- ✓ MAC: (a×b)+accumulator
- ✓ 9 operations via opcode
- ✓ Saturating arithmetic
- ✓ Status flags (OVF, UNF, ZERO, SIGN)

## Test Coverage

| Module | Tests | Pass Rate |
|--------|-------|-----------|
| Phase 1-3 | ~100+ | Comprehensive |
| Phase 4 | 56 | 76.8% |
| Phase 5 | 79 | 94.9% |
| **Total** | **135+** | **~85%** |

## Independence

✓ Both modules can be built separately  
✓ Each has own CMakeLists.txt  
✓ No inter-module dependencies  
✓ Shared utilities only (phase1_utils.h)

## Next Steps

1. Run tests to verify: `./bin/tb_phase4_mac`
2. Examine output formatting
3. Consider Phase 6 (pipelined variant)
4. Plan integration with processor core
