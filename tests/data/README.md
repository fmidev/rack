

Test data
=========

The Rack repository is kept light: apart from a few small files in [static](./static/),
**test data is not stored in it**. Only developers who run the tests that need data have to
download or generate it, with the [Makefile](./Makefile) of this directory or the commands below.

Data is stored in `tests/cache/`, which is shared by the tests and not in git. 
The test environments (`tests/cli-tests/env/*`) reach it through symbolic links, which are in git.
In a fresh clone, such a link points to nothing until the data has been retrieved.

Getting data
------------

Run these in this directory (`tests/data`), unless told otherwise.

| Data | Command | Directory | Notes |
| ---- | ------- | --------- | ----- |
| Radar volumes from Finland (FMI) | `make get-data-fmi` | `cache/data-fmi/` | Public S3 bucket. One environment only: `make get-data-fmi ENV=overhanging` |
| Radar volumes from OPERA | `make get-data-europe` | `cache/data-europe/` | The archive keeps the last 24 hours only |
| Radar volumes from BALTRAD | `make get-data-nordic` | `cache/data-nordic/` | Not downloaded: links local copies in `data-opera-orig/` |
| Synthetic volumes | see below | `cache/data-synth-*/` | Generated with `rack` |
| Small volume for unit tests | none, in git | `static/` | |

`make help` lists the targets.

### Synthetic data

The documentation page [1-create-test-data.dox](../../src/main/1-create-test-data.dox) 
creates synthetic volumes, and checks them. Run it with:

```
make -C tests/cli-tests tests DOX_SOURCES=
```

This is run in the root of the repository. It requires `rack`, the Python package 
[rack](../../python/rack), ImageMagick, gnuplot and Inkscape (or ImageMagick for SVG).
`make tests` in `cli-tests` always runs this page first.

The targets `make get-data-synth-geom` and `make get-data-synth-precip` create further data.

Which data does an environment need?
------------------------------------

The links of an environment tell it: their names give the time and the radar, and their targets
the data set. For example, in `tests/cli-tests/env/overhanging`:

```
ls -l data/
202608221500_radar.polar.fivih.h5 -> data-fmi/2026-08-22/fivih/202608221500_radar.polar.fivih.h5
```

`make get-data-fmi` downloads the files listed in `env/*/data/`.

`composite-nordic` cannot be downloaded yet: its data (of 2014-08-22) comes from local copies,
and the public bucket does not have it. `make get-data-fmi` also tries its Finnish files, and fails for them.

To download single files:

```
scripts/rack-get-data-fmi.sh 202609261800_radar.polar.fi{anj,kan,kau,luo,nur,kes,kor,kuo,pet,uta,vih,vim}.h5
```

Small static data for unit tests
--------------------------------

Directory [static](./static/) contains a few small files that are stored in the repository
(currently `volume-small.h5`, a three-sweep volume from Utajärvi, 2014-08-27 09:00 UTC).
They are shared: the Rack-specific [unit tests](../unit-tests-rack/README.md) read them
(path in environment variable `TEST_DATA`), and the cli-tests link them to their environments.
Keep these files small and never modify them in tests.

Adding data to examples and tests
---------------------------------

Link the files to the environment of the test, and add the links to git, not the data.
For example, for an environment `ENV`, after downloading:

```
cd tests/cli-tests/env/$ENV
mkdir data
cd data/
ln -s ../../../../cache/data-fmi
ln -s data-fmi/2026-09-26/fivih/202609261800_radar.polar.fivih.h5 .
```
