rack
====


A command-line program for processing weather radar data:

* Anomaly detection and removal
* Meteorological products (CAPPI, MAX, EchoTop, Pseudo-RHI, etc)
* Radar image compositing (mosaicking)
* Conversions and data sampling
* Command-line interface
* File formats: HDF5, PNG, TXT (and GeoTIFF)
* Online [documentation](https://fmidev.github.io/rack/)
* Quick [installation](./INSTALL.md) guide
* Notes for [building Docker image](./src/DOCKER.md)
  * Quay.io status: [![Docker Repository on Quay](https://quay.io/repository/fmi/rack/status "Docker Repository on Quay")](https://quay.io/repository/fmi/rack)


Documentation
-------------

Rack has two kinds of documentation:

* **Using Rack**: commands and examples are in the [online documentation](https://fmidev.github.io/rack/),
  generated with Doxygen from [src/main/*.dox](src/main) and the source code.
* **Working on Rack**: installing, building, testing and distributing the code are described in
  the Markdown (`*.md`) files of this repository, like [INSTALL.md](INSTALL.md) and [tests/README.md](tests/README.md).

### Publishing the online documentation

The pages are built into `doc/rack/html` with `make doc`, and published from [docs/](docs) by GitHub Pages.
Doxygen settings are in [Doxyfile.ini](Doxyfile.ini); `Doxyfile` is generated, so don't edit it.

```bash
make doc-publish PUBLISH_OPTS=--dry-run    # build, and report what would change in docs/
make doc-publish                           # build, update docs/ and stage the changes
```

The example pictures come from your local test outputs ([tests/](tests)), so run the tests first.
[scripts/rack-publish-docs.py](scripts/rack-publish-docs.py) stops if a picture has shrunk to less than half;
keep the published versions with `PUBLISH_OPTS=--keep-shrunk`, or publish a good one with `--accept <name>`.
Review the result, then commit it.

![Rack cover](docs/cover/rack-cover.png)
