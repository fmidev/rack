
Unit Tests
==========

This directory contains example/test programs for the **Drain** utility library
(`src/drain/`, namespace `drain`).  Drain is a collection of general-purpose
C++ classes — data structures, string utilities, image primitives, projections —
that are independent of Rack's core topic (weather radar processing).
It was originally a separate library.

Each program corresponds to one Drain class, serves as both a usage example and
a basic test harness, and may also contain experimental or exploratory code.
The name `NAME-example` rather than `NAME-test` reflects this dual role.


Naming convention
-----------------

```
src/NAME-example.cpp  →  bin/NAME-example
```

`NAME` is (mostly) the name of the corresponding `drain::` class.

Current programs:

| Binary                  | Class                  | Topic                              |
| ----------------------- | ---------------------- | ---------------------------------- |
| `bin/Flags-example`     | `drain::Flags`         | Bit-flag enumerations              |
| `bin/JSONtree-example`  | `drain::JSONtree`      | JSON tree parsing and manipulation |
| `bin/Proj6-example`     | `drain::Proj6`         | Map projections (PROJ library)     |
| `bin/StringMapper-example` | `drain::StringMapper` | String template / variable substitution |


Usage
-----

```bash
# Build all binaries and run their test calls
make tests

# Build only
make build

# Build a single binary
make bin/Proj6-example

# List available binaries
make list

# Clean build artefacts
make clean
```

Running `make tests` builds all programs and then calls each one with the
argument `test`:

```bash
bin/Flags-example test
bin/JSONtree-example test
...
```

The `test` argument triggers a set of basic checks specific to that class.
Running a program without arguments (or with other arguments) activates its
interactive/exploratory mode instead.


Build details
-------------

Sources in `src/*.cpp` are compiled against a drain static library built from
`src/drain/` (which is a symlink to `../../src/drain`).  Compiler flags follow
the main project: `g++ -std=c++17 -O3 -Wall -fopenmp`.


Future source directories
-------------------------

Additional source directories are planned:

- **rack examples** — programs exercising Rack-specific classes (HDF5, ODIM,
  products, …)
- **extended tests** — more involved test programs that do not fit cleanly as
  documentation examples

These will sit alongside `src/` as sibling directories.  The Makefile will
compile them the same way, picking up sources by wildcard.
