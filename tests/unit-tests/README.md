# Drainage Tests

This directory contains example programs that demonstrate various features of the drain library. These tests serve as both usage examples and validation of library functionality.

## Compilation

The tests are built using a Makefile-based system that creates standalone executables from the source files in `tests/src/`.

### Prerequisites
- The drain library must be available (see root `Makefile` and `setup.sh` for setup)
- Standard build tools: `g++`, `make`

### Building Tests

Navigate to the tests directory and use `make`:

```bash
cd tests/

# Build all test binaries
make all

# Build a specific test
make bin/Variables-example

# Show available targets
make help

# List all available test binaries
make list

# Clean build artifacts
make clean
```

The Makefile compiles each `src/*.cpp` file into a corresponding executable in the `bin/` directory, linking against the static drain library (`../Build/libdrain.a`).

## Usage

Each test executable is a standalone program that demonstrates specific drain library functionality. Run them directly to see output or test behavior:

```bash
# Run a test to see its output
./bin/Variables-example

# Many tests accept command-line arguments
./bin/Variables-example arg1 arg2
```

The tests cover various aspects of the drain library including:
- Variable handling and type conversion
- Image processing operations
- Data structures and utilities
- Command-line interfaces

## Examples

- **Variables-example**: Demonstrates variable assignment, type handling, and HTML output generation using drain's VariableT and TreeHTML classes.
- **Image-example**: Shows basic image operations and data structures.
- **CommandBank2-example**: Illustrates command registration and execution patterns.

For detailed behavior, run individual tests or examine their source code in `src/`.

## Legacy Test Scheme

This directory previously used a different testing approach with shell scripts. For reference, the older method involved:

### Prerequisites
```
cd tests/
ln -sv ../src/drain .
```

### Usage Examples
```
cd tests/

# Basic compilation and dry run
pikamake.sh drain/examples/Image-example.cpp
./Image-example

# Compile given modules
./make-drain-examples.sh drain/examples/{Log,Proj6}-example.cpp

# Compile and test all
./make-drain-examples.sh

# Compile and run given modules with valgrind
./make-drain-examples.sh valgrind drain/examples/{Log,Proj6}-example.cpp

# Compile and run all with valgrind
./make-drain-examples.sh valgrind
```