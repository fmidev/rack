#!/bin/bash


# VERSION=$( $TARGET --version | head -1 )
# VERSION=$( fgrep __RACK_VERSION__ main/rack.h | cut -d' ' -f 3 | tr -d '"' )
# VERSION=$( fgrep RACK_VERSION main/rack.h | tr '(),' '\t\t.' | cut -f2 )
# Spaces are removed: Version<>(22,2,0, "beta") gives 22.2.0.beta
VERSION=$( fgrep RACK_VERSION main/rack.h | tr '(,)' '|.|' | tr -d \'\"' ' | cut -d'|' -f 2)
RACK_LATEST="rack-${VERSION}"


echo "# Installing '$RACK' (rack-${VERSION}) "

CONF='install-rack.cnf'
if [ -f $CONF ]; then
    source $CONF
else
    echo "# Config file $CONF missing?"
fi

prefix=${prefix:-"/usr/local"}
#echo "# Using prefix=$prefix"
echo "# Copying executable 'rack' to ${prefix}/bin/"

mkdir -v --parents ${prefix}/bin
if ! cp -vi ./rack "${prefix}/bin/${RACK_LATEST}"; then
    echo "# Copy failed"
    ls -ld ${prefix}/bin/
    exit 1
fi

pushd ${prefix}/bin
ln -s "${RACK_LATEST}" rack || ln -si "${RACK_LATEST}" rack || echo "# Link 'rack' not changed"
popd

INSTALL_SCRIPTS='Y'
read -e  -i "$INSTALL_SCRIPTS" -p "  Install rack shell scripts as well? " INSTALL_SCRIPTS

INSTALL_SCRIPTS=${INSTALL_SCRIPTS^}

if [ "${INSTALL_SCRIPTS}" == 'Y' ]; then
    for i in ../scripts/rack*.sh; do
	TARGET=${i##*/}
	cp -vu $i ${prefix}/bin/${TARGET%.*}
    done
fi

#read -e  -i "$INSTALL_SCRIPTS" -p "  Install rack scripts as well? " INSTALL_SCRIPTS
if [ "$PYTHON_DIR" != 'xxx' ]; then
    echo "Python dir set: \$PYTHON_DIR=$PYTHON_DIR"
    echo "To install Python utilities, run: install-python.sh"
    exit 0
else
    mkdir -v --parents ${PYTHON_DIR}/rack/
    # including __init__.py
    for i in ../python/rack/*.py; do
	TARGET=${i##*/}
	cp -vu $i ${PYTHON_DIR}/rack/
    done
    PYTHONPATH_STRIP=${PYTHONPATH//"${PYTHON_DIR}"/}
    if [ "$PYTHONPATH_STRIP" == "$PYTHONPATH" ]; then
	echo "Consider setting:"
	echo "export PYTHONPATH='${PYTHONPATH:+$PYTHONPATH:}${PYTHON_DIR}'"
    fi
    #$PYTHONPATH
fi
