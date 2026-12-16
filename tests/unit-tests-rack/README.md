Unit Tests: Rack-specific classes
=================================

Example/test programs for the classes of Rack that are specific to weather radar data:
ODIM paths and metadata, quantities and encodings, HDF5 input/output, and some product operators
(`src/data/`, `src/hi5/`, `src/radar/`, `src/product/`; namespace `rack`).
General-purpose classes (namespace `drain`) are tested in [../unit-tests](../unit-tests/README.md),
and experimental programs in [../unit-tests-extra](../unit-tests-extra/README.md).

The programs follow the same convention as in `unit-tests`:

```
src/NAME-example.cpp  →  bin/NAME-example
bin/NAME-example test    # runs the checks; exit code 0 = passed
```

Checks are written with `DRAIN_TEST` / `DRAIN_CHECK` (`src/drain/util/Test.h`) and the program stops
at the first failure. Without the argument `test`, a program runs in its demo mode.


Current programs
----------------

| Binary                | Classes                                | Topic                                              |
| --------------------- | -------------------------------------- | -------------------------------------------------- |
| `Hi5Read-example`     | `hi5::Reader`, `Hi5Tree`               | Reading ODIM HDF5 files (structure, attributes, arrays) |
| `Hi5Write-example`    | `hi5::Writer`                          | Writing HDF5 files and reading them back           |
| `ODIM-example`        | `rack::PolarODIM`, `DataTools`         | ODIM metadata collected from a tree                |
| `ODIMPath-example`    | `rack::ODIMPath`, `ODIMPathMatcher`    | ODIM path elements, paths and matchers             |
| `Quantity-example`    | `ValueScaling`, `EncodingODIM`, `Quantity`, `QuantityMap` | Scaling, encodings and default quantities |
| `CappiOp-example`     | `rack::CappiOp`                        | Pseudo CAPPI: quality of `undetect` lowered by beam height (`undetectHalfHeight`) |


Usage
-----

```bash
make tests     # build and run all the tests
make build     # build only
make list      # list the programs
make clean     # remove binaries, the Rack library and out/
```

Programs are run in directory `out/`, so any files they write do not end up in the source tree.
(`Hi5Write-example` writes temporary HDF5 files there and removes them.)


Build details
-------------

* `src/drain` and the Rack source directories (`src/data`, `src/hi5`, `src/radar`, `src/main`, `src/product`)
  are symbolic links to the main source tree, so the includes are written as in Rack itself
  (`#include "data/ODIM.h"`).
* `libdrain.a` is built in [../unit-tests](../unit-tests/) and shared.
  `bin/librack-core.a` is built here from `src/data`, `src/hi5` and `src/radar`, plus the product operators
  listed in `RACK_PRODUCTS` in the Makefile (from `src/product`). The `src/main` directory (commands) is
  linked but not yet compiled into the library: tests of commands would need it. Add directories to
  `RACK_DIRS`, or operators to `RACK_PRODUCTS`, in the Makefile if needed, except `main/main.cpp`
  that contains `main()`.
* HDF5 flags are in the Makefile (`EXTRA_CCFLAGS`, `EXTRA_LDFLAGS`); adjust if HDF5 is installed elsewhere.
* The Makefile does not track header changes: after editing a header, run `make clean`.
* Shared rules are in [../Makefile.unit](../Makefile.unit).


Test data
---------

The programs read the files of the shared test data directory [../data/static](../data/static/)
(currently `volume-small.h5`, a small three-sweep volume), which is the same data that
[cli-tests](../cli-tests/README.md) link to their environments (`cli-tests/data` is a link to `tests/data`).
There is only one copy of each file. The directory is passed to programs in environment variable
`TEST_DATA` by `make tests`; the function `getTestDataFile()` in `src/TestData.h` returns the path (and falls
back to `../../data/static`, valid in `out/`).

Rules for data used in unit tests:

* keep the files small (the repository stores them), and do not modify them in tests;
* write files only in the current directory (`out/`) and remove them afterwards;
* larger or downloaded data (`make get-data` in [../data](../data/README.md)) is for cli-tests, not for unit tests.


Known limitations recorded in the tests
---------------------------------------

* `hi5::Reader` does not read the attributes of datasets (arrays), like `CLASS`, `IMAGE_VERSION` or user attributes;
  they are written to files but not read back (`TODO: read attributes` in `Hi5Read.cpp`). `Hi5Read-example` and
  `Hi5Write-example` record the current behaviour; update them if this is implemented.


Adding a test
-------------

1. Write `src/NAME-example.cpp` with `run_tests()` and a `main()` that calls it for argument `test`
   (copy the structure from any existing program).
2. Run `make tests`. A program that does not (yet) compile can be listed in `SKIPPED` in the Makefile.
