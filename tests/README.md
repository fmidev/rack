
Testing Rack
============

Quick start
-----------

```bash
make tests
```

This runs all test suites in sequence via their standard `make tests` entry point:

```
static-tests → unit-tests → unit-tests-rack → cli-tests → python-tests
```

Test data must be available first — see [Data](#data) below.


Test suites
-----------

Each suite lives in its own subdirectory and exposes a `make tests` target so it
can be run standalone or through this top-level Makefile.

| Directory                          | What it tests                              |
| ---------------------------------- | ------------------------------------------ |
| [static-tests](./static-tests/)    | C++ source analysis (no compilation)       |
| [unit-tests](./unit-tests/)        | C++ `drain` library: essential, general classes |
| [unit-tests-rack](./unit-tests-rack/) | C++ Rack-specific classes (ODIM, HDF5, quantities) |
| [unit-tests-extra](./unit-tests-extra/) | C++ experimental / not yet streamlined programs (not in the routine run) |
| [image-tests](./image-tests/)      | Image operator output (pending)            |
| [cli-tests](./cli-tests/)          | Command-line examples from the manual      |
| [python-tests](./python-tests/)    | Python3 `rack` package                     |


### static-tests

Runs C++ static analysis tools on the source tree without compiling anything.
Currently uses [cppcheck](https://cppcheck.sourceforge.io/) with C++17 rules
covering warnings, style, performance and portability.  Results are written to
`static-tests/log/`.  See [static-tests/README.md](./static-tests/README.md)
for checker configuration and how to add more tools.


### unit-tests

Builds and runs small example programs from `unit-tests/src/` against a local
drain library.  Each `src/*.cpp` compiles to a binary in `bin/` and is executed
as a sanity check.  See [unit-tests/README.md](./unit-tests/README.md).

XML-based classes (HTML, SVG, GDAL metadata, SLD) are unit-tested only as element trees and short
output strings; syntax checking (`xmllint`) of complete output files is done in cli-tests.


### unit-tests-rack

The same convention for the classes that are specific to weather radar data: ODIM paths and metadata,
quantities and encodings, HDF5 reading and writing. Links the `drain` library of `unit-tests` and
a Rack core library built from `src/data`, `src/hi5` and `src/radar`.
Test data comes from `data/static` (variable `TEST_DATA`), the same files that cli-tests use.
See [unit-tests-rack/README.md](./unit-tests-rack/README.md).


### unit-tests-extra

General (`drain`) programs that are experimental or not yet streamlined. Not run by the top-level `make tests`;
run them with `make unit-tests-extra`. See [unit-tests-extra/README.md](./unit-tests-extra/README.md).


The three `unit-tests*` directories share their build rules in [Makefile.unit](./Makefile.unit). All of them run their
programs in a local, git-ignored directory `out/` (removed by `make clean`), like cli-tests do in their environments;
files for the documentation are written only on purpose, see
[unit-tests/README.md](./unit-tests/README.md#output-and-documentation-files).


### image-tests

Tests for image operators.  Not yet wired into the top-level `make tests` run;
see [image-tests/README.md](./image-tests/README.md).


### cli-tests

Tests the documented `rack` command-line examples.  The Python module
`rack.doxymoron` scans Doxygen-formatted `.dox` source files, extracts
`\code` and `\~exec` blocks, runs them in isolated environment directories
under `cli-tests/env/`, and validates output files against references stored in
`env/*/reference/`.  Supported file types include HDF5 (text diff), PNG/TIFF
(pixel similarity ≥ 95 %), GeoTIFF (geographic metadata diff) and SVG/XML.

Test data is not stored in the repository. If links in an `env/` directory point to
nothing, see [data/README.md](./data/README.md) for how to download or generate the data.

See [cli-tests/README.md](./cli-tests/README.md) for the full configuration
reference, including per-file test specs, `--on-mismatch` behaviour and how to
run a single code block from a `.dox` file.


### python-tests

Runs the Python `unittest` suite for the `rack` package (located under
`python-tests/python/rack/tests/`).  Covers modules including `rack.composite`,
`rack.pseudorhi`, `rack.vpr`, `rack.stats` and `rack.doxymoron`.

```bash
# All tests
make tests

# Verbose
cd python-tests && python3 -m unittest discover -s rack/tests -v

# Single module
python3 -m unittest -v rack.tests.test_prog_gnuplot
```

See [python-tests/README.md](./python-tests/README.md) for more examples.


Data
----

Test data is kept under [`data/`](./data/) and is shared across suites.
Individual test environments typically access it via soft links.

```bash
make get-data   # download radar volumes and reference files
make get-maps   # download background map tiles
```

| Subdirectory       | Contents                              |
| ------------------ | ------------------------------------- |
| `data/data-fmi`    | Radar volumes from Finland            |
| `data/data-nordic` | Radar volumes from BALTRAD / Nordic   |
| `data/data-europe` | Radar volumes from OPERA              |

See [data/README.md](./data/README.md) for details on retrieving and linking
data into test environments.


Geographic configuration
------------------------

Reusable projection and area definitions (`.cnf` / `.json` format) used by
several test environments are collected under [`geoconf/`](./geoconf/).
