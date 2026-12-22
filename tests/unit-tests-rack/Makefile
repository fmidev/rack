# Unit tests of Rack-specific (weather radar) classes: ODIM, HDF5 I/O, quantities, ...
# Markus Peura fmi.fi
#
# Links against libdrain.a (built in ../unit-tests) and librack-core.a (built here from the
# Rack sources linked in src/). Shared rules are in ../Makefile.unit.

DRAIN_LIBRARY := ../unit-tests/bin/libdrain.a
RACK_LIBRARY  := bin/librack-core.a

EXTRA_CCFLAGS := -I/usr/include/hdf5/serial
EXTRA_LDFLAGS := -L/usr/lib/x86_64-linux-gnu/hdf5/serial -lhdf5

# Programs under construction or not (yet) compiling; see README.md
SKIPPED :=


include ../Makefile.unit

# Rack source directories compiled into the library (main/ with its main() is excluded)
RACK_DIRS    := data hi5 radar
RACK_SOURCES := $(foreach d,$(RACK_DIRS),$(wildcard src/$(d)/*.cpp))
# Product operators tested here, with the base classes they need
RACK_PRODUCTS := CappiOp CumulativeProductOp PolarProductOp ProductBase
RACK_SOURCES += $(patsubst %, src/product/%.cpp, $(RACK_PRODUCTS))
RACK_OBJECTS := $(patsubst src/%.cpp, bin/%.o, $(RACK_SOURCES))

$(RACK_LIBRARY): $(RACK_OBJECTS)
	@ mkdir -p $(dir $@)
	ar rcs $@ $(RACK_OBJECTS)

bin/%.o: src/%.cpp
	@ mkdir -p $(dir $@)
	$(CC) $(CXXFLAGS) $(CCFLAGS) -c -o $@ $<

# The general library is built in ../unit-tests
$(DRAIN_LIBRARY):
	$(MAKE) -C ../unit-tests bin/libdrain.a

clean:
	-rm -rf out
	-rm -f bin/*-example $(RACK_LIBRARY)
	-rm -rf $(addprefix bin/,$(RACK_DIRS) product)
