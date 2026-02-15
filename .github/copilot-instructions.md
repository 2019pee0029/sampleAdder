# SystemC HLS Project - Copilot Instructions

## Project Overview
This is a **SystemC High-Level Synthesis (HLS) example** demonstrating a combinational logic adder module. It's a demonstration project with three core components: the module interface (`include/adder.h`), module implementation (`src/adder.cpp`), and a testbench (`testbench/tb_adder.cpp`).

## Architecture & Key Components

### Module Structure
- **Adder Module** (`include/adder.h`): A SystemC `SC_MODULE` with:
  - Two input ports: `sc_in<int> a`, `sc_in<int> b`
  - One output port: `sc_out<int> sum`
  - A combinational `SC_METHOD` that triggers on changes to inputs (sensitive to `a` and `b`)
  - Simple logic: `sum = a + b`

### File Organization
- `include/` - Module interface definitions (header-only declarations)
- `src/` - Module implementations (duplicates header; both define the `SC_MODULE`)
- `testbench/tb_adder.cpp` - Simulation environment with test vectors and `sc_main()`
- `CMakeLists.txt` - Build configuration using CMake
- `scripts/run.sh` - Automated build and execution workflow

## Build & Execution Workflow

### Build Commands
```bash
cd build
cmake ..
make
./testbench/tb_adder
```

Or use the provided script:
```bash
./scripts/run.sh
```

### Key Build Details
- CMake requires `find_package(SystemC REQUIRED)` - SystemC must be installed
- Creates two executables: `adder` (module only) and `tb_adder` (with testbench)
- Build directory should be isolated in `build/`

## Development Conventions

### SystemC-Specific Patterns
1. **Module Definition**: Use `SC_MODULE()` macro with constructor `SC_CTOR()`
2. **Process Types**: 
   - `SC_METHOD` for combinational logic (as in `compute_sum()`)
   - `SC_THREAD` for sequential logic (as in testbench's `generate_test_vectors()`)
3. **Sensitivity Lists**: Specify port/signal changes that trigger execution (`sensitive << a << b`)
4. **Port Access**: Use `.read()` to read input values, `.write()` for outputs
5. **Timing**: Use `wait(time, SC_NS)` for delays in threads

### Testbench Pattern
- Instantiate module as pointer in testbench constructor: `adder_inst = new adder("name")`
- Bind signals to ports in constructor: `adder_inst->port(signal)`
- Define test vectors in `SC_THREAD` process
- Call `sc_stop()` to end simulation
- Main entry point is `sc_main(int argc, char* argv[])`

## Common Tasks

### Adding a New Module
1. Create header in `include/NewModule.h` with `SC_MODULE` definition
2. Optionally add implementation in `src/NewModule.cpp`
3. Add test instantiation in testbench with signal bindings
4. Update `CMakeLists.txt` to include new source files

### Adding Test Vectors
- Edit `testbench/tb_adder.cpp` in the `generate_test_vectors()` method
- Use `.write()` on signals, `.read()` to check outputs
- Add `wait()` calls between test steps for simulation time advancement

### Debugging
- Print values using `cout` (included via `systemc.h`)
- Check output timing by examining `wait()` calls and sensitivity lists
- Verify port connections in testbench constructor bindings

## External Dependencies
- **SystemC Library**: Required; must be installed on system
  - Version: CMake looks for standard SystemC installation
  - Provides headers, libraries for simulation kernel
- **CMake 3.10+**: For build configuration

## Notes for AI Agents
- The module implementation in `src/adder.cpp` duplicates the header declaration - consolidation could be considered if expanding the project
- Test output format uses `cout` without explicit flushing; output appears after simulation completion
- Module uses simple combinational logic; no clock-based behavior (would require `SC_CTHREAD` if needed)
