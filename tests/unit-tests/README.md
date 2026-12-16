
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

Test macros (`drain/util/Test.h`)
---------------------------------

```cpp
DRAIN_TEST("title", expectEqual, value, reference);   // also expectNotEqual, expectTrue, expectFalse
DRAIN_TEST_EXCEPTION("title", v.at(10));              // passes if the code throws a std::exception
DRAIN_TEST_NO_EXCEPTION("title", v.at(1));            // passes if the code does not throw
```

The code of `DRAIN_TEST_EXCEPTION` may contain commas and several statements; it is wrapped in a lambda and run inside
try-catch, which is why it needs a macro: as an ordinary argument it would be evaluated (and throw) before the test starts.
The errors of `Logger::error()` are exceptions as well. A failed test throws, which stops the program (rc ≠ 0).
Output is coloured (VT100) if the log is a terminal; programs comparing log text should set `drain::Log::USE_VT100 = false`.

Current programs
----------------

The compiled binaries are in directory `bin/`.

| Binary                 | Class                    | Topic                                          |
| ---------------------- | ------------------------ | ---------------------------------------------- |
| `FilePath-example`     | `drain::FilePath`        | Splitting and composing file paths             |
| `Bank-example`         | `drain::Bank`            | Registry of cloneable classes (basis of commands) |
| `Cloner-example`       | `drain::Cloner`          | Cloning of objects of unknown derived classes  |
| `Command-example`      | `drain::Command`, `SimpleCommand`, `BasicCommand` | Command parameters, assignment and copying |
| `CommandBank-example`  | `drain::CommandBank`, `Script`, `Program` | Command registry: keys, scripts, running, help |
| `Flags-example`        | `drain::Flags`           | Bit-flag enumerations                          |
| `Image-example`        | `drain::image::Image`, `Channel`, `ImageTray` | Geometry, types, channels, scaling, copying, overlap |
| `ImageCodeMap-example` | `drain::ImageCodeMap`, `drain::Legend`, `drain::image::Palette`, `PaletteEntry` | Threshold-indexed code maps and palettes |
| `JSONtree-example`     | `drain::JSONtree`        | JSON tree parsing and manipulation             |
| `Proj6-example`        | `drain::Proj6`           | Map projections (PROJ library)                 |
| `RegExp-example`       | `drain::RegExp`          | Regular expressions                            |
| `Sprinter-example`     | `drain::Sprinter`        | Printing objects and containers with layouts   |
| `StringBuilder-example` | `drain::StringBuilder`  | Concatenating arguments with a separator       |
| `StringMapper-example` | `drain::StringMapper`    | String template / variable substitution        |
| `StringTools-example`  | `drain::StringTools`     | Split, trim and replace                        |
| `StringWrapper-example` | `drain::StringWrapper`  | Strings that accept enum values                |
| `TextStyle-example`    | `drain::TextStyle`       | Text colours and styles (VT100)                |
| `Time-example`         | `drain::Time`            | Parsing and formatting of time                 |
| `TreeHTML-example`     | `drain::TreeHTML`        | HTML element tree                              |
| `TreeSLD-example`      | `drain::image::TreeSLD`  | Styled Layer Descriptor (GeoServer) tree       |
| `TreeSVG-example`      | `drain::image::TreeSVG`  | SVG element tree                               |
| `TreeXML-example`      | `drain::TreeXML`         | Generic XML element tree                       |
| `TreeXML-GDAL-example` | `drain::image::TreeGDAL` | GDAL metadata XML tree                         |
| `Type-example`         | `drain::Type`            | Type codes, conversions, limits, guessing from strings |
| `VariableFormatter-example` | `drain::VariableFormatter` | Substring and printf-style value formatting |
| `Variable-example`     | `drain::Variable`, `VariableMap` | Assignment, appending with separators, conversions, maps |
| `FlexVariable-example` | `drain::FlexibleVariable` | Own memory (Variable mode) vs. linked external target (Reference mode) |
| `SmartVariable-example` | `Variable`, `FlexibleVariable`, `Reference` | Initialisation and assignment from all kinds of sources |
| `SmartMap-example`     | `drain::SmartMap`, `VariableMap`, `ReferenceMap` | Setting values by keys, strings and lists |
| `FlexMap-example`      | `drain::FlexVariableMap` | Copying, assigning, importing and linking entries |
| `ReferenceMap-example` | `drain::ReferenceMap`    | Linking struct members, copyStruct(), setValues() |
| `Castable-example`     | `drain::Castable`        | Typed access to any memory: assign, link, separators |
| `Caster-example`       | `drain::Caster`          | Put/get of values across basic types |
| `Convert-example`      | `drain::Convert`         | Conversions between basic types, strings, Variables |
| `Dictionary-example`   | `drain::Dictionary`      | Key-value lookup in both directions |
| `Path-example`         | `drain::Path`            | Paths: root, separators, append, splice |
| `Tree-example`         | `drain::Tree`            | Tree types (ordered, multi), paths, erase |
| `UniTuple-example`     | `drain::UniTuple`        | Tuple-like classes: geometry, range, point, rectangle |
| `PseudoTuple-example`  | `drain::PseudoTuple`     | Struct members as tuple elements |
| `GeoFrame-example`     | `drain::image::GeoFrame` | Projection, bounding boxes, pixel lookup |
| `ImageConf-example`    | `drain::image::ImageConf` | Geometry, scaling, coordinate policy linked to maps |
| `Distance-example`     | `drain::image::DistanceModel` | Distance transform chains for 4/8/16-connected topologies |
| `Histogram-example`    | `drain::Histogram`       | Bins, container and image statistics |
| `Fuzzy-example`        | `drain::FuzzyStep`, `Triangle`, `Bell`, ... | Fuzzy functions at characteristic points |
| `Log-example`          | `drain::Log`, `Logger`   | Verbosity filtering, formats, exceptions |
| `Test-example`         | `drain::Test`            | The test macros themselves, incl. `DRAIN_TEST_EXCEPTION` |
| `JSONreader-example`   | `drain::JSONreader`      | Reading values and arrays from JSON text |
| `Serializer-example`   | `drain::PythonSerializer` | Python-syntax output of containers |
| `StringMatcher-example` | `drain::StringMatcher`, `StringMatcherList` | Literal and regExp matching |
| `TextReader-example`   | `drain::TextReader`      | Scanning segments and values from streams |
| `TextDecorator-example` | `drain::TextDecorator`  | VT100 codes of text styles |
| `Variables-example`    | `drain::Variable`, `FlexibleVariable`, `Reference` | Fundamentals, and the HTML tables of the Doxygen documentation |
| `XML-example`          | `drain::SelectXML`, `drain::ClassXML`, `drain::StringWrapper` | CSS selectors and enum-valued strings |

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
argument `test`, in directory `out/`:

```bash
bin/Flags-example test
bin/JSONtree-example test
...
```

The `test` argument triggers a set of basic checks specific to that class.
Running a program without arguments (or with other arguments) activates its
interactive/exploratory mode instead.


Output and documentation files
------------------------------

All the example and test programs of the three `unit-tests*` directories are run in directory `out/`
(as are the programs of [cli-tests](../cli-tests/README.md) in their `env` directories): it is local, git-ignored and
removed by `make clean`. Tests should not need to write files; if they do, they write to the current directory only,
and remove the files when possible. (The directory could also be replaced by a link to a shared cache directory.)

Some programs generate files *for the documentation*, for example the HTML tables included by Doxygen in the
documentation of `Variable` (`\htmlinclude VariableT-ctors-Variable.html`). The convention follows cli-tests:

| Directory    | Contents                                                                        |
| ------------ | ------------------------------------------------------------------------------- |
| `out/`       | what the programs generate (local, git-ignored)                                   |
| `reference/` | certified correct outputs, in version control (like `env/*/reference/` in cli-tests) |
| `doc/`       | a link to the Doxygen input directory (`../../doxygen`); the published files      |

The tests never write to `reference/` or `doc/`. `Variables-example` generates the HTML tables to `out/` and
compares the constructor and assignment tables byte by byte with `reference/` (and the reference with `doc/`, if it exists), so an
unintended change in the HTML output, or in the behaviour of the Variable classes, is detected.
When the change is intentional: review `out/`, then

```bash
make certify-html   # out/ -> reference/
make doc-files      # reference/ -> doc/ (overwrites the published files; keep a copy)
```

The assignment tables (`VariableT-assign-*.html`) are certified like the constructor tables. The certified version differs from
the earlier documentation: a bool is shown as "true"/"false" (not "1"/"0") in a string cell, and the row of `void * nullptr`
is a single cell (the variable becomes empty, type void) instead of a junk cell for each type.
Handle these files with care: they appear in the published documentation. The directory `doxygen/` (repository root)
is tracked only as an empty directory (a `.gitignore`); its contents are generated and may be emptied before the tests,
so `reference/` is the tracked, certified copy. Without `doc/` the comparison to the documentation is skipped.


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


Related test directories
------------------------

The programs of this directory are the *essential* ones: general, critical `drain` classes with nothing
specific to weather radar. They are run on every release check, so they must be fast, deterministic, and
need no data files or external services. Other kinds of unit tests are in sibling directories that share
the conventions and the build rules ([../Makefile.unit](../Makefile.unit)):

| Directory                                       | Contents                                             | In routine `make tests`? |
| ----------------------------------------------- | ---------------------------------------------------- | ------------------------ |
| [unit-tests](.)                                 | general (`drain`) classes: essential, critical       | yes                      |
| [unit-tests-rack](../unit-tests-rack/README.md)   | Rack-specific classes: ODIM, HDF5, quantities        | yes                      |
| [unit-tests-extra](../unit-tests-extra/README.md) | general but experimental / not yet streamlined       | no (`make unit-tests-extra`) |

Rule of thumb: a class of namespace `drain` that Rack depends on goes here; a class of namespace `rack`
(or anything that needs radar data) goes to `unit-tests-rack`; exploratory programs go to `unit-tests-extra`
until they have been streamlined. The libdrain.a library used by the others is built here (`bin/libdrain.a`).


Moving programs between the directories
---------------------------------------

A program is promoted from [unit-tests-extra](../unit-tests-extra/README.md) by moving its file
(`git mv ../unit-tests-extra/src/NAME-example.cpp src/`) and removing `NAME-example` from `TESTED`
in the extra Makefile. Nothing else is needed: the Makefile picks the sources by wildcard.
Before moving, check that the program

* supports `bin/NAME-example test` and exits with 0 when the checks pass;
* writes no files (here programs are run in this directory, not in `out/`);
* needs no input data (use [unit-tests-rack](../unit-tests-rack/README.md) for programs that read test data).
