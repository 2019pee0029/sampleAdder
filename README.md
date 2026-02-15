# systemc-hls-project

This project is a SystemC High-Level Synthesis (HLS) example that demonstrates the creation of a simple adder module. Below is an overview of the project structure and the purpose of each file.

## Project Structure

```
systemc-hls-project
├── include                # Header files
│   └── adder.h           # Example SystemC module header
├── src                    # Source files
│   └── adder.cpp         # Implementation of SystemC module
├── testbench              # Testbench code
│   └── tb_adder.cpp      # Testbench for the adder module
├── scripts                # Buildrun scripts
│   └── run.sh            # Script to automate build and run
├── CMakeLists.txt        # Build configuration
├── .gitignore            # Git ignore file
└── README.md             # Project documentation
```

## File Descriptions

- **include/adder.h**: Contains the header definition for the SystemC module, including class declarations and method signatures.
  
- **src/adder.cpp**: Implements the SystemC module defined in `adder.h`, containing the logic for the adder functionality.

- **testbench/tb_adder.cpp**: Contains the testbench code for the adder module, setting up the simulation environment and testing the adder's functionality.

- **scripts/run.sh**: A shell script used to automate the build and run process for the project, including commands to compile the code and execute the simulation.

- **CMakeLists.txt**: Configuration file for CMake, specifying how to build the project, including source files, include directories, and required libraries.

- **.gitignore**: Specifies files and directories to be ignored by Git, such as build artifacts and temporary files.

## Setup Instructions

1. Clone the repository to your local machine.
2. Navigate to the project directory.
3. Run the `run.sh` script to build and execute the simulation.

## Usage

After building the project, the testbench will run automatically, and you will see the results of the adder module's functionality in the console output.

## Additional Information

For any issues or contributions, please refer to the project's GitHub page or contact the project maintainer.