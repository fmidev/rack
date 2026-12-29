

# General help
help:
	@ cat Makefile | grep '^[a-z][a-z\-]*' -B 1 | cut -d ':' -f1
#	@ cat Makefile | grep '^[a-z.-]\+:' | cut -d':' -f1 | tr ':' '|'


# Future goal, all here:
# DOX_SOURCES := $(wildcard src/*.cpp)
DOX_SOURCES := src/main/compositing.dox

# Setup pages (test data etc.) are named src/main/<digit>-<name>.dox. They are always run
# first, in digit order, even if DOX_SOURCES does not match them.
# (searched via ../../src, as the src link may not exist yet)
DOX_SETUP := $(patsubst ../../%,%,$(sort $(wildcard ../../src/main/[0-9]-*.dox)))

# Options for rack.doxymoron, e.g. make tests DOXYMORON_OPTS='--on-mismatch quit'
DOXYMORON_OPTS =

# Run all the tests in the Rack documentation
# (rack.doxymoron takes one file at a time; stop at the first failing one)
tests: src out ../cache ../cache/mapcache
	@ set -e; for f in $(DOX_SETUP) $(filter-out $(DOX_SETUP),$(sort ${DOX_SOURCES})); do \
	echo "== $$f"; \
	python3 -m rack.doxymoron ${DOXYMORON_OPTS} $$f; \
	done


# Run SVG tests (deprecating)
# test-svg:
#	cd ../demo && ./test-svg.sh


# ====== Misc ======
# The env/ directories link to these (not in git, so create them in a fresh clone)
../cache ../cache/mapcache:
	@ mkdir --parents $@

src:
	@ ln -s ../../src $@

out:
	@ mkdir --parents ../$@
	@ ln -sfn ../$@ $@
#	@mkdir -v --parents $@

# Save help lines of a command
%.hlp: out
	ls out/$@ || rack --help $* > out/$@

%.hlp.md: out
#rack --helpTable $* | awk 'NR==1{print; h=$$0; gsub(/[^|]/,"-",h); print h} NR>1{print}' > out/$@
	rack --helpTable $*  > out/$@

# The arg should be a text file, with extension .txt.cut or .dat.cut
%.cut:
# Pick header (practically all of it)
	head -20 $* | fgrep '#' > $@ || true
# Pick 5 first lines of data
#       fgrep -v '#' $*.dat | head -5 >> $@
	fgrep -v '#' $* | head -5 >> $@
# Add "clip-clip marker"
	echo '...\n\t...\n\t\t...' >> $@
# Finally append 5 last lines of data
	tail -5 $* >> $@



# get-data:
#	@ echo "Arguments:"
#	@ cd data/ && make help | grep '^get-data'
#	@ echo "Move to subdir data and issue 'make help' for more info"

# ====== Data retrieval ======


# Convert get-data-X-Y-Z target name to cache/X/Y/Z directory path
# DATA_DIR = cache/$(subst -,/,$(patsubst get-data-%,%,$@))
# DATA_DIR = cache/$(subst -,/,$(patsubst get-%,%,$@))
# DATA_DIR = cache/$(patsubst get-%,%,$@)



# Ensure cache dir
#cache:
#	@ mkdir -v --parents ./cache

# Ensure link to cache dir
#data/cache: cache
#	@ ln -vsf ../cache data/cache

# Remove sample data from cache
#clean-data-cache:
# Warning: rm -vrf.
# For safety, path starts with a literal identifier ("cache" etc.)
# ... and start deletion from subdirectories. Note: cache/Cache.md 
#	rm -vrf cache/data-*/

#clean-map-cache:
#	rm -vrf cache/mapcache/

# Link scripts of the distribution
# scripts:
#	@ ln -vs ../scripts

# Retrieve open data of the Finnish Meteorological Institute

cache:
	ln -s ../cache

# Ensure directory for downloaded maps
mapcache: cache
	mkdir --parents cache/mapcache
	ln -sf cache/mapcache .

# Clear directory for downloaded maps
mapcache-clear:
	@ rm -vrf cache/mapcache/* 

# Retrieve maps for env-directories (soft file links 'map-*.png')
maps-get-all: mapcache
#for i in env/*/; do ln -s ../mapcache $i; done
	for i in `find env/*/ -type l -iname 'map-*.png'`; do \
	echo $${i}; python3.12 -m rack.maps `readlink $${i}`; \
	echo; \
	done
	@ echo "Ok"

# Prepare the map for each environment
maps-get-new: mapcache out/
	DIR=$${PWD}; for i in env/composite-*/; do cd $${i}; make maps-clean maps-all; cd $${DIR}/; done

# Optional
mapcache-links:
	@for i in env/*/; do ln -sv ../mapcache $i; done



# Specific maps (deviating from defaults)

# Colourful OPERA


# Gulf of Finland
#mapcache/map-gulf-gray.png: mapcache
#	python3 -m rack.maps --BBOX='-15000,6508000,625000,6892000' --mapServer OPENFMI --mapLayers 'Basemaps:naturalearthgray' --SIZE 640,384 --PROJ 3067 --mapLink $@

# Gulf of Finland
#mapcache/map-gulf.png: mapcache
#	python3 -m rack.maps --BBOX='-15000,6508000,625000,6892000' --mapServer default --SIZE 640,384 --PROJ 3067 --mapLink $@

#mapcache/map-kiira.png: mapcache
#	python3 -m rack.maps --BBOX='-47793,6427699,631909,7104304' --mapServer default  --SIZE 1000,1000 --PROJ 3067 --mapLink $@


