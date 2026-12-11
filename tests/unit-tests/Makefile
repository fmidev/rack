# Unit tests of the general (non-radar) drain classes
# Markus Peura fmi.fi
#
# Builds the static drain library (bin/libdrain.a) from src/drain and compiles src/*-example.cpp
# against it. Shared rules are in ../Makefile.unit.

DRAIN_LIBRARY := bin/libdrain.a

include ../Makefile.unit

OBJ_DIR := ./bin
DRAIN_SOURCES := $(wildcard src/drain/*.cpp) $(wildcard src/drain/*/*.cpp)
DRAIN_OBJECTS := $(patsubst src/%.cpp, $(OBJ_DIR)/%.o, $(DRAIN_SOURCES))

# Build a static drain library from the compiled drain object files
$(DRAIN_LIBRARY): $(DRAIN_OBJECTS)
	@ mkdir -p $(dir $@)
	ar rcs $@ $(DRAIN_OBJECTS)

# Compile drain object files if needed
$(OBJ_DIR)/%.o: src/%.cpp
	@ mkdir -p $(dir $@)
	$(CC) $(CXXFLAGS) $(CCFLAGS) -c -o $@ $<

# HTML tables of the Doxygen documentation (\htmlinclude in Variable and related headers).
# The tests generate them to out/ and compare with the certified files in reference/ (see Variables-example).
# After an intentional change: review the new tables in out/, then
#   make certify-html   copy the new constructor and assignment tables from out/ to reference/ (certify them)
#   make doc-files      publish the certified tables to doc/ (a link to the Doxygen input directory ../../doxygen);
#                       OVERWRITES the files there (doxygen/ contents are git-ignored, generated)
.PHONY: certify-html doc-files
certify-html: run-Variables-example
	cp -v out/VariableT-ctors-*.html out/VariableT-assign-*.html reference/

doc-files: reference
	cp -v reference/VariableT-*.html doc/

# Remove binaries, the drain library and the output directory
clean:
	-rm -rf $(RUN_DIR)
	-rm -f bin/*.o bin/*-example $(DRAIN_LIBRARY)
	-rm -rf bin/drain
