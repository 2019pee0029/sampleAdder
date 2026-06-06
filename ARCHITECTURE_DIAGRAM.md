# SystemC HLS Project - Architecture Diagram

## Segregated Module Structure

```
╔════════════════════════════════════════════════════════════════════════════╗
║                    SYSTEMC HLS PROJECT ROOT                               ║
║                                                                            ║
║  Master CMakeLists.txt                                                     ║
║  └─ Orchestrates both modules via add_subdirectory()                       ║
╚════════════════════════════════════════════════════════════════════════════╝
                                    │
                 ┌──────────────────┴──────────────────┐
                 │                                     │
    ┌────────────▼─────────────┐         ┌─────────────▼──────────────┐
    │ SAMPLE ADDER CORE        │         │  ALU MODULE                │
    │ (Phases 1-3)             │         │  (Phases 4-5)              │
    │                          │         │                            │
    │ CMakeLists.txt           │         │ CMakeLists.txt             │
    │                          │         │                            │
    ├─ Phase 1: Basic Adder    │         ├─ Phase 4: MAC Unit        │
    │  └─ adder.h              │         │  └─ mac_unit.h            │
    │  └─ tb_adder.cpp         │         │  └─ tb_phase4_mac.cpp     │
    │                          │         │                            │
    ├─ Phase 2: Parametrized   │         ├─ Phase 5: Full ALU        │
    │  ├─ parametrized_adder.h │         │  ├─ alu.h (9 opcodes)     │
    │  ├─ saturating_adder.h   │         │  ├─ tb_phase5_alu.cpp     │
    │  └─ testbenches (3)      │         │  │                        │
    │                          │         │  └─ Status Flags:         │
    ├─ Phase 3: Multiplier     │         │     ✓ OVERFLOW            │
    │  ├─ multiplier.h         │         │     ✓ UNDERFLOW           │
    │  ├─ phase1_utils.h       │         │     ✓ ZERO                │
    │  └─ tb_phase3_mult.cpp   │         │     ✓ SIGN                │
    │                          │         │                            │
    └────────────────────────┬─┘         └──────────────┬─────────────┘
                             │                          │
                             └──────────────┬───────────┘
                                            │
                                            ▼
                          ┌─────────────────────────────┐
                          │  BUILD OUTPUT: build/bin/   │
                          │                             │
                          │ Sample Adder Core:          │
                          │  • tb_adder.exe             │
                          │  • tb_parametrized_adder    │
                          │  • tb_phase1_enhanced       │
                          │  • tb_phase2_sat_adder      │
                          │  • tb_phase3_multiplier     │
                          │                             │
                          │ ALU Module:                 │
                          │  • tb_phase4_mac.exe        │
                          │  • tb_phase5_alu.exe        │
                          │                             │
                          │ Total: 7 executables        │
                          └─────────────────────────────┘
```

## Module Independence

```
┌──────────────────────────────────────────────────────────────────┐
│                        SAMPLE ADDER CORE                         │
│  ┌──────────────────────────────────────────────────────────┐   │
│  │ Include Files (5)                                        │   │
│  │  ├─ adder.h (Phase 1)                                   │   │
│  │  ├─ parametrized_adder.h (Phase 2)                      │   │
│  │  ├─ saturating_adder.h (Phase 2)                        │   │
│  │  ├─ multiplier.h (Phase 3)                              │   │
│  │  └─ phase1_utils.h (shared testing)                     │   │
│  └──────────────────────────────────────────────────────────┘   │
│  ┌──────────────────────────────────────────────────────────┐   │
│  │ Build Targets (5 executables)                            │   │
│  │  ├─ tb_adder                                             │   │
│  │  ├─ tb_parametrized_adder                                │   │
│  │  ├─ tb_phase1_enhanced                                   │   │
│  │  ├─ tb_phase2_saturating_adder                           │   │
│  │  └─ tb_phase3_multiplier                                 │   │
│  └──────────────────────────────────────────────────────────┘   │
└──────────────────────────────────────────────────────────────────┘

                    ✗ NO DEPENDENCIES ✗
                   (Can be built alone)

┌──────────────────────────────────────────────────────────────────┐
│                          ALU MODULE                              │
│  ┌──────────────────────────────────────────────────────────┐   │
│  │ Include Files (3)                                        │   │
│  │  ├─ mac_unit.h (Phase 4)                                │   │
│  │  ├─ alu.h (Phase 5)                                     │   │
│  │  └─ phase1_utils.h (shared testing)                     │   │
│  └──────────────────────────────────────────────────────────┘   │
│  ┌──────────────────────────────────────────────────────────┐   │
│  │ Build Targets (2 executables)                            │   │
│  │  ├─ tb_phase4_mac                                        │   │
│  │  └─ tb_phase5_alu                                        │   │
│  └──────────────────────────────────────────────────────────┘   │
└──────────────────────────────────────────────────────────────────┘
```

## Phase Relationship Map

```
                    PHASES 1-3                      PHASES 4-5
                                                    
              SAMPLE ADDER CORE                      ALU MODULE
                                                    
        Phase 1: Basic Adder (4-bit)     Phase 4: MAC Unit (8-bit×8-bit+16)
               │                                      │
               ├─ simple combinational          ├─ multiply-accumulate
               ├─ no overflow handling          ├─ 16-bit saturation
               └─ foundation                    └─ building block for ALU
               
        Phase 2: Parametrized (N-bit)    Phase 5: Full ALU (16-bit)
               │                                      │
               ├─ template-based                ├─ 9 operations
               ├─ overflow detection            ├─ 4-bit opcode
               ├─ saturating arithmetic         ├─ 4 status flags
               └─ reusable for any width        └─ comprehensive unit
               
        Phase 3: Multiplier (8×8→16)
               │
               ├─ basic multiplication
               ├─ combined with MAC in Phase 4
               └─ extended to 16×16 in Phase 5 ALU
```

## Data Flow Diagram (Example: Phase 5 ALU)

```
                    16-bit Inputs
                    ┌────────┬────────┐
                    │        │        │
                    a        b    accumulator
                    │        │        │
                    └────┬───┴────┬───┘
                         │       │
                    ┌────▼──┬────▼─────┐
                    │ 4-bit │          │
                    │Opcode │ ALU UNIT │
                    └────┬──┴────┬─────┘
                         │       │
              ┌──────────┼───────┼──────────┐
              │          │       │          │
              ▼          ▼       ▼          ▼
         16-bit      4-bit Status
         Result      Flags
         
         • OVF (Overflow)
         • UNF (Underflow)
         • ZERO
         • SIGN
```

## Test Coverage Visualization

```
SAMPLE ADDER CORE (Phases 1-3):
  Phase 1 (Basic Adder):     ████████████████████ Comprehensive
  Phase 2 (Parametrized):    ████████████████████ Template tested
  Phase 3 (Multiplier):      ████████████████████ 10+ vectors

ALU MODULE (Phases 4-5):
  Phase 4 (MAC Unit):        ██████████████░░░░░░ 76.8% (56 tests)
  Phase 5 (Full ALU):        ███████████████████░ 94.9% (79 tests)
```

## Segregation Benefits Diagram

```
                    ┌─────────────────┐
                    │   BEFORE        │
                    │                 │
                    │ Monolithic      │
                    │ CMakeLists.txt  │
                    │ (mixed phases)  │
                    └────────┬────────┘
                             │
                    ┌────────▼────────┐
                    │ Hard to:        │
                    │ • Maintain      │
                    │ • Extend        │
                    │ • Test          │
                    │ • Reuse         │
                    └─────────────────┘

                         ──────────────

                    ┌─────────────────┐
                    │   AFTER         │
                    │                 │
                    │ Segregated      │
                    │ Module-based    │
                    │ (organized)     │
                    └────────┬────────┘
                             │
        ┌────────────────────┼────────────────────┐
        │                    │                    │
   ┌────▼─────┐         ┌────▼─────┐        ┌────▼──────┐
   │ Sample    │         │ Master   │        │ ALU       │
   │ Adder     │────────▶│ CMake    │◀───────│ Module    │
   │ Core      │         │ (clean)  │        │ (clean)   │
   └──────────┘         └────┬─────┘        └───────────┘
       │                      │
       ├─ Easy to:            ├─ Simple orchestration
       │  • Maintain          ├─ Clear dependencies
       │  • Extend            ├─ Independent testing
       │  • Test              └─ Easy to reuse
       │  • Reuse
       │
       └─ Phases 1-3 ready for deployment
```

## Build System Architecture

```
              CMakeLists.txt (Root)
              
              set(SYSTEMC_HOME ...)
              set(SYSTEMC_LIBRARIES ...)
              set(CMAKE_RUNTIME_OUTPUT_DIRECTORY bin/)
              
              ┌─────────────────────────────────┐
              │   add_subdirectory(modules)     │
              └──────┬────────────────┬─────────┘
                     │                │
         ┌───────────▼──┐    ┌────────▼────────┐
         │sample_adder_ │    │  alu_module/    │
         │core/         │    │  CMakeLists.txt │
         │CMakeLists.txt│    │                 │
         │              │    └────────┬────────┘
         │set(TESTBENCH │             │
         │_PHASE*)      │             │
         │add_executable│             │
         │target_link_  │             │
         │libraries     │             │
         └──────┬───────┘             │
                │                     │
                └──────────┬──────────┘
                           │
                    ┌──────▼──────┐
                    │  Linking    │
                    │ (common lib)│
                    └──────┬──────┘
                           │
                   ┌───────▼────────┐
                   │   build/bin/   │
                   │ (7 executables)│
                   └────────────────┘
```

## File Organization Summary

```
Total Project Files:

include/  (8 headers - shared and module-specific)
├─ phase1_utils.h
├─ adder.h
├─ parametrized_adder.h
├─ saturating_adder.h
├─ multiplier.h
├─ mac_unit.h
└─ alu.h

src/      (1 implementation file)
└─ adder.cpp

testbench/ (7 test programs)
├─ tb_adder.cpp
├─ tb_parametrized_adder.cpp
├─ tb_phase1_enhanced.cpp
├─ tb_phase2_saturating_adder.cpp
├─ tb_phase3_multiplier.cpp
├─ tb_phase4_mac.cpp
└─ tb_phase5_alu.cpp

CMakeLists/ (3 configuration files)
├─ CMakeLists.txt (root)
├─ sample_adder_core/CMakeLists.txt
└─ alu_module/CMakeLists.txt

Organized structure allows independent module development and testing
```

---

**Architecture Diagram Version**: 1.0  
**Last Updated**: June 6, 2026  
**Project Status**: ✓ COMPLETE (Phases 1-5, Segregated)
