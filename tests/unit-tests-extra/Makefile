# Extra programs: general (non-radar) examples that are experimental, exploratory or not yet streamlined.
# Markus Peura fmi.fi
#
# Not part of the routine release checks. "make build" compiles the programs that compile with the
# current drain library; "make tests" runs only the programs listed in TESTED, that is, those
# supporting "bin/NAME-example test". Shared rules are in ../Makefile.unit.

DRAIN_LIBRARY := ../unit-tests/bin/libdrain.a

# Programs implementing the 'test' convention
TESTED := Math-example LookUp-example

# Programs that do not compile (yet) with the current drain library
SKIPPED :=


include ../Makefile.unit

# The general library is built in ../unit-tests
$(DRAIN_LIBRARY):
	$(MAKE) -C ../unit-tests bin/libdrain.a

clean:
	-rm -rf out
	-rm -f bin/*-example
