# Test Programs Build System
# Markus Peura fmi.fi
#
# Makefile for building test programs in tests/src/*.cpp
# Links against a static drain library built in ../Build/libdrain.a
#

.PHONY: all clean help list tests

# Build configuration (matching root Makefile)
CC := g++
#CXXFLAGS := -std=gnu++14 -O3 -Wall -fmessage-length=0 -fopenmp
CXXFLAGS := -std=gnu++17 -O3 -Wall -fmessage-length=0 -fopenmp
#CCFLAGS := -I. -I.. -Isrc -I../src -I/usr/include/geotiff
CCFLAGS := -Isrc  -I/usr/include/geotiff
LDFLAGS := -lproj -lpng -ltiff -lgeotiff

# Source files
CLASSES :=
TEST_SOURCES := $(wildcard src/${CLASSES}*-example.cpp)

# Binary targets in bin/
TEST_BINARIES := $(patsubst src/%.cpp, bin/%, $(TEST_SOURCES))

RUN_TESTS := $(patsubst bin/%, run-%, $(TEST_BINARIES))
# Note: run-* targets are intentionally NOT declared .PHONY — GNU Make skips
# pattern rule search for phony targets. Since no run-* files ever exist on
# disk, Make always treats them as out-of-date and runs the recipe.
# TESTS := $(patsubst src/%.cpp, bin/%, $(TEST_SOURCES))

# Drain library build
# OBJ_DIR := ../Build
# DRAIN_SOURCES := $(wildcard ../src/drain/*.cpp) $(wildcard ../src/drain/*/*.cpp)
# DRAIN_OBJECTS := $(patsubst ../src/%.cpp, $(OBJ_DIR)/%.o, $(DRAIN_SOURCES))
# OBJ_DIR := ./Build
OBJ_DIR := ./bin
DRAIN_SOURCES := $(wildcard src/drain/*.cpp) $(wildcard src/drain/*/*.cpp)
DRAIN_OBJECTS := $(patsubst src/%.cpp, $(OBJ_DIR)/%.o, $(DRAIN_SOURCES))
DRAIN_LIBRARY := $(OBJ_DIR)/libdrain.a

# Default target
help:
	@echo "Tests Makefile for building example binaries from tests/src"
	@echo
	@echo "Targets:"
	@ cat Makefile | grep '^[a-z][a-z\-]*' -B 1 | cut -d ':' -f1

# Make all the unit tests
tests: $(RUN_TESTS)

# Each run-NAME target builds bin/NAME (if needed) then runs it; Make stops on first failure
run-%: bin/%
	@echo $<
	$< test
	@echo


# Build add the example programs
build: $(TEST_BINARIES)


# Create bin directory
# bin:
#	mkdir -p bin

# Pattern rule to build test binaries
bin/%: src/%.cpp $(DRAIN_LIBRARY)
	@ mkdir -vp $(dir $@)
	$(CC) $(CXXFLAGS) $(CCFLAGS) -o $@ $< $(DRAIN_LIBRARY) $(LDFLAGS)

# Build a static drain library from the compiled drain object files
$(DRAIN_LIBRARY): $(DRAIN_OBJECTS)
	@ mkdir -vp $(dir $@)
	ar rcs $@ $(DRAIN_OBJECTS)

# Compile drain object files if needed
$(OBJ_DIR)/%.o: src/%.cpp
	@ mkdir -vp $(dir $@)
	$(CC) $(CXXFLAGS) $(CCFLAGS) -c -o $@ $<

# Clean target
clean:
	-rm bin/*.o
	-rm bin/*-example
	-rm -rf bin/drain

# Clean 
_clean_old:
	rm -rf bin
	rm  $(DRAIN_OBJECTS)
	rm  $(DRAIN_LIBRARY)

# Show available tests
list:
	@echo "Available test programs:"
	@echo "\t" $(TEST_BINARIES)
	@echo "Usage :"
	@echo "\t" 'bin/*_example test'
