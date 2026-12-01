
Static Tests
============

Static analysis of the Rack C++ source code, run without compiling or executing any code.


Usage
-----

```bash
make tests      # run all configured checks
make cppcheck   # run a specific checker
make help       # list available targets
```

Results are written to `log/` (created on first run).


Source tree
-----------

`src/` is a symlink to `../../src`.  The following subdirectories are checked:

| Subdirectory | Contents                        |
| ------------ | ------------------------------- |
| `drain`      | General-purpose utility library |
| `fmi`        | FMI-specific extensions         |
| `hi5`        | HDF5 / ODIM I/O layer           |
| `main`       | Rack main program               |
| `odim`       | ODIM data model                 |
| `product`    | Radar product algorithms        |
| `radar`      | Radar signal processing         |


Checkers
--------

### cppcheck

[cppcheck](https://cppcheck.sourceforge.io/) performs static analysis without
a compilation database.  It is run with:

- `--std=c++17` — matches the project build standard
- `--enable=warning,style,performance,portability` — broad but practical rule set
- `--suppress=missingIncludeSystem` — avoids noise from system headers not on cppcheck's path
- `-I src` — allows cppcheck to follow project-internal includes
- `-j 4` — parallel execution

Results are written to `log/cppcheck.log`.

The checker currently runs in **report mode** (exit 0 regardless of findings).
To make findings fail the build, add `--error-exitcode=1` to `CPPCHECK_FLAGS`
in `Makefile`.

Known categories of findings in the existing code base include uninitialized
members in copy constructors and unused parameters — these are pre-existing and
tracked separately.


Extending
---------

Add a new checker by:

1. Appending its name to `CHECKS` in `Makefile`.
2. Writing a matching target that runs the tool and tees output to `$(LOGDIR)/<tool>.log`.

`clang-tidy` is installed and is a natural next step once a compilation
database (`compile_commands.json`) is available.
