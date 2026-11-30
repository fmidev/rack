# Test Programs Build System
# Markus Peura fmi.fi
#
# Makefile for building test programs in tests/src/*.cpp
# Links against a static drain library built in ../Build/libdrain.a
#

.PHONY: all clean help list

# Build configuration (matching root Makefile)
CC := g++
#CXXFLAGS := -std=gnu++14 -O3 -Wall -fmessage-length=0 -fopenmp
CXXFLAGS := -std=gnu++17 -O3 -Wall -fmessage-length=0 -fopenmp
#CCFLAGS := -I. -I.. -Isrc -I../src -I/usr/include/geotiff
CCFLAGS := -Isrc  -I/usr/include/geotiff
LDFLAGS := -lproj -lpng -ltiff -lgeotiff

# Source files
TEST_SOURCES := $(wildcard src/*.cpp)

# Binary targets in bin/
TEST_BINARIES := $(patsubst src/%.cpp, bin/%, $(TEST_SOURCES))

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
	@ cat Makefile | grep '^[a-z][a-z\-]*' -B 1 | cut -d ':' -f1

tests: build
	for i in bin/*-example; do echo $${i}; $${i} test; echo; done


# Deprecated
help-old:
	@echo "Tests Makefile for building example binaries from tests/src"
	@echo
	@echo "Usage:"
	@ X="`cat Makefile | grep -i '^[a-z][a-z\.\-]\+:' | cut -d' ' -f1 | tr -d ':'`"; echo make \[ $$X ... \]
	@echo
	@echo "Targets:"
	@echo "  all           Build all test binaries in tests/bin/"
	@echo "  help          Show this help"
	@echo "  list          List available test binaries"
	@echo "  clean         Remove tests/bin/"
	@echo "  bin/*-example    Build a single binary by source name"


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
	mkdir -p $(dir $@)
	ar rcs $@ $(DRAIN_OBJECTS)

# Compile drain object files if needed
$(OBJ_DIR)/%.o: src/%.cpp
	mkdir -p $(dir $@)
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
