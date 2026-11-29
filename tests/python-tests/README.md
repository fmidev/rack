

Python tests
============

Rack distribution contains a complementary Python3 package `rack`, providing
utilities for testing and using the \c rack main program (C++).
The package is located at [python/rack](../../python/rack).
The central modules are listed below:

| Module            | Description              |
| ----------------- | ------------------------ |
| \c rack.composite | Creating command lines to produces radar image composites|
| \c rack.pseudorhi | Creating "pseudo" RHI:s (vertical intersections)         |
| \c rack.vpr       | Compuing and illustrating vertical profiles              |
| \c rack.stats     | Producing and displayin[python/rack/tests]g statistics radar volumes  
| \c rack.doxymoron | Testing the documented command line examples, see [tests/cli-tests](../clitests) |
|||

The Python tests configured in this directory focus mostly on rack.composite and rack.pseudorhi and \c rack.vpr .
The tests are located in:
- [python/rack/tests](https://github.com/fmidev/rack/tree/main/python/rack/tests)



Some examples:

```
# General
python3 -m unittest discover -s rack/tests
python3 -m unittest discover -s rack/tests -v

# Module specific
# Example: `rack.prog` - `test_prog*.py`
python3 -m unittest rack/tests/test_prog.py
python3 -m unittest rack/tests/test_prog_rack.py -v
python3 -m unittest rack/tests/test_prog_gnuplot.py -v

# More examples
python3 -m unittest -v rack.tests.test_typical
python3 -m unittest -v rack.tests.test_maps

# Direct path vs $PYTHON_PATH (module)
python3 -m unittest    rack/tests/test_composer.py 
python3 -m unittest -v rack.tests.test_composer

# GnuPlot tests
python3  -m unittest -v rack.tests.test_prog_gnuplot
python3  -m unittest -v rack.tests.test_prog_gnuplot.TestGnuPlot.test_plot
python3  -m unittest -v rack.tests.test_prog_gnuplot.TestGnuPlot.test_plot_entries
python3  -m unittest -v rack.tests.test_prog_gnuplot.TestGnuPlot.test_plot_expr_and_datafile_fail
```
