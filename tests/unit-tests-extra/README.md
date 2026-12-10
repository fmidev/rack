Unit Tests: Extra programs
==========================

General (non-radar) example programs of the `drain` library that are **not** part of the routine test run:
experimental, exploratory or "future option" programs, and programs not yet streamlined to the
`test` convention of [../unit-tests](../unit-tests/README.md). The programs originate from
the earlier, separate `drain` test directory; those that have a streamlined counterpart in `unit-tests` are not copied here.

When a program here has been streamlined and is worth keeping in the release checks, move it to
`../unit-tests/src` and remove it from this directory.


Status
------

* All the programs in `src/*-example.cpp` compile against the current `drain` library (`make build`).
* Only the programs listed in `TESTED` in the Makefile are run by `make tests`.
  These support `bin/NAME-example test` as in `unit-tests`:

  | Binary             | Topic                                          |
  | ------------------ | ---------------------------------------------- |
  | `Math-example`     | `drain::Matrix` and `Vector`: inverse, products |
  | `LookUp-example`   | `drain::FunctorLookUp`: accuracy of the tables |

* The other programs ignore the argument `test` and run in their demo mode (some read standard input
  or write files, like images and HTML pages). They are run in directory `out/`, which is not in version control.
  Some contain `assert` statements that fail in their demo mode; see below.

To streamline a program: add `run_tests()` and the `test` branch in `main()` as in
[../unit-tests](../unit-tests/README.md#naming-convention), and add its name to `TESTED` in the Makefile.


Usage
-----

```bash
make build         # compile all the programs
make tests         # run the programs listed in TESTED
make bin/Path-example && (cd out && ../bin/Path-example)   # run a single demo
make list
make clean
```

From the directory `tests`: `make unit-tests-extra`. This is intentionally not part of `make tests` there.


Findings recorded while streamlining
------------------------------------

* Streamlined here first and then promoted to [../unit-tests](../unit-tests/README.md): `Time`, `Image`, `Type`,
  `VariableFormatter`, `Cloner`, `Bank`, `Command`, `CommandBank` (was `CommandBank2`) and `Variables`. Findings: `drain::Time` starts from the current time: a field missing from the input format (like seconds in `%Y%m%d%H%M`)
  keeps the current value, so `Time("201811162258", "%Y%m%d%H%M")` gives different seconds on each run.
  The test uses formats with `%S`.
* Programs that abort in demo mode (checked with the argument `test`, which is not a valid input for them):
  `Histogram-example`, `TextDecorator-example`. They are candidates for streamlining.
* Candidates for promotion to `unit-tests`: see the list in the section below.
* `test.h` is a small header of macros used by some of the programs (`TEST_EQUALITY`, ...), older than
  `drain/util/Test.h`.


Candidates for streamlining
---------------------------

Ordered by importance for Rack (the numbers are the lines in the original programs):

1. ~~Command infrastructure~~ (done: `Cloner`, `Bank`, `Command`, `CommandBank` are in `unit-tests`).
2. ~~Variables~~ (done: `Variable`, `FlexVariable`, `SmartVariable`, `SmartMap`, `FlexMap`, `ReferenceMap` are in `unit-tests`).
   Left here: `Parameter-example` (622) and `ParameterMap-example` (319), considered experimental (not used in Rack code),
   and `Variable-ctors-example` (412), an earlier generator of the HTML constructor tables, now superseded by
   `Variables-example` of `unit-tests` (which also compares the tables with `reference/`); candidate for removal.
3. **Conversions and containers:** `Castable-example`, `Caster-example`, `Convert-example`, `Dictionary-example`,
   `Path-example`, `Tree-example`, `UniTuple-example`, `PseudoTuple-example`.
4. **Images and geometry:** `GeoFrame-example`, `Histogram-example`, `ImageConf-example`, `Distance-example`, `Fuzzy-example`.
5. **Others:** `JSONreader-example`, `Serializer-example`, `StringMatcher-example`, `TextReader-example`, `TextDecorator-example`,
   `Log-example`, `Zarr-example`.
6. **Probably staying here:** `Som-example`, `Som-weighted-image-example`, `Neural-example`, `EM-example`
   (experimental algorithms; valuable but not critical).
