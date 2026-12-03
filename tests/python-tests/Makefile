
PYTHON=python3

# General help
help:
	@ cat Makefile | grep '^[a-z][a-z\-]*' -B 1 | cut -d ':' -f1
#	@ cat Makefile | grep '^[a-z.-]\+:' | cut -d':' -f1 | tr ':' '|'


# Run all the Python tests
tests: python/rack/
	cd python && ${PYTHON} -m unittest discover -s rack/tests -v
	touch $@

# Run a specific Python test
test_prog_%.py:
	cd python && ${PYTHON} -m unittest rack/tests/$@
	@ echo Examples of other tests:
	@ echo python3 -m unittest -v rack.tests.test_prog_gnuplot.TestGnuPlot.test_plot

