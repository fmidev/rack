# Map retrieval designed for Rack tests by rack.doxymoron


.PRECIOUS: *.png 

PYTHON=python3.12
BASENAME := $(notdir $(CURDIR))

# Default geographical configuration (Europe)
EPSG=3035
BBOX=2379694,1227288,6179967,5627586
SIZE=640,768

# Read local geographical configuration
include geo.cnf


# General help
help:
	@ cat Makefile | grep '^[a-z][a-z\-]*' -B 1 | cut -d ':' -f1

#help-maps:
#	@ echo "Usage: make [target]"
#	@ X="`cat Makefile | grep -i '^[a-z][a-z\.\-]\+:' | cut -d' ' -f1 | tr -d ':'`"; echo make \[ $$X ... \]

# Ensure basic background map.
default-map: out/map-${BASENAME}.png

# Copy default backgroud map to output directory (Doxygen input directory)
out/map-${BASENAME}.png: maps-all
	@ cp -vi map-${BASENAME}.png out/ 

# map-${BASENAME}.png: all-maps

maps-all: map-TOPO-WMS.png map-world-map-combo-en.png 
	@ echo "Retrieved $@ $*"


map-%.png:
	-${PYTHON} -m rack.maps --mapLink $@ ./mapcache/EPSG:${EPSG}/BBOX=${BBOX}_LAYERS=$*_SIZE=${SIZE}_STYLES=.png && ln -vf  $@ out/map-${BASENAME}.png
# && ln -sv $@ map-${BASENAME}.png 

maps-clean:
	@ rm -vf map-*.png
