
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

Current programs
----------------

| Binary                     | Class                    | Topic                                          |
| -------------------------- | ------------------------ | ---------------------------------------------- |
| `bin/FilePath-example`     | `drain::FilePath`        | Splitting and composing file paths             |
| `bin/Flags-example`        | `drain::Flags`           | Bit-flag enumerations                          |
| `bin/ImageCodeMap-example` | `drain::ImageCodeMap`, `drain::Legend`, `drain::image::Palette`, `PaletteEntry` | Threshold-indexed code maps and palettes |
| `bin/JSONtree-example`     | `drain::JSONtree`        | JSON tree parsing and manipulation             |
| `bin/Proj6-example`        | `drain::Proj6`           | Map projections (PROJ library)                 |
| `bin/RegExp-example`       | `drain::RegExp`          | Regular expressions                            |
| `bin/StringMapper-example` | `drain::StringMapper`    | String template / variable substitution        |
| `bin/TextStyle-example`    | `drain::TextStyle`       | Text colours and styles (VT100)                |
| `bin/TreeHTML-example`     | `drain::TreeHTML`        | HTML element tree                              |
| `bin/TreeSLD-example`      | `drain::image::TreeSLD`  | Styled Layer Descriptor (GeoServer) tree       |
| `bin/TreeSVG-example`      | `drain::image::TreeSVG`  | SVG element tree                               |
| `bin/TreeXML-example`      | `drain::TreeXML`         | Generic XML element tree                       |
| `bin/TreeXML-GDAL-example` | `drain::image::TreeGDAL` | GDAL metadata XML tree                         |
| `bin/XML-example`          | `drain::SelectXML`, `drain::ClassXML`, `drain::StringWrapper` | CSS selectors and enum-valued strings |

Some examples include auxiliary files. For example, `src/ImageCodeMap-example.inc` is a palette
definition written as a C++ brace-enclosed initializer list (like the built-in palettes of Rack);
it is `#include`d into the code and tested as a part of `ImageCodeMap-example`.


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


Scope of XML-based tests
------------------------

The XML-based formats (HTML, SVG, GDAL metadata, SLD) are tested here at the level of the
element trees: node types, tags, attributes, styles, text, children and the *exact
string* produced for a small tree (compared with `DRAIN_TEST`).

**Syntax checking ("linting") of complete XML files is not a unit-test task.**
It belongs to [cli-tests](../cli-tests/README.md), where the full output files
produced by `rack` (and the documentation examples) are validated with `xmllint`.
So, when adding XML unit tests:

* do compare short, hand-written expected strings, but do not try to validate whole documents,
  schemas or well-formedness here;
* do not write output files from the `test` mode; render to a `std::stringstream` instead;
* schema validation of SLD (`xsi:schemaLocation`) and loading it in GeoServer are also outside the unit tests;
  `Palette::exportSLD` (the mapping of palette entries to `ColorMapEntry` elements) is tested in
  `ImageCodeMap-example`, and the SLD tree itself in `TreeSLD-example`;
* if a bug is found in the output syntax (like a missing space between a tag and an attribute),
  add a unit test for that small case *and* rely on cli-tests to catch the rest.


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
