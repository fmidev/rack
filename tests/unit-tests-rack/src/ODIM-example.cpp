/*

    Copyright 2001 - 2017  Markus Peura, Finnish Meteorological Institute (First.Last@fmi.fi)


    This file is part of Rack for C++.

    Rack is free software: you can redistribute it and/or modify
    it under the terms of the GNU Lesser Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    any later version.

    Rack is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU Lesser Public License for more details.

    You should have received a copy of the GNU General Public License
    along with Rack.  If not, see <http://www.gnu.org/licenses/>.

 */

/*
 *  ODIM metadata structures (PolarODIM) filled from the attributes of a Hi5Tree.
 *  Test data: tests/data/static/volume-small.h5
 */

#include <cmath>
#include <cstring>
#include <iostream>
#include <sstream>

#include <drain/Log.h>
#include <drain/util/Test.h>

#include "hi5/Hi5.h"
#include "hi5/Hi5Read.h"
#include "data/DataTools.h"
#include "data/PolarODIM.h"

#include "TestData.h"

using namespace rack;

template <class T>
std::string str(const T & x){
	std::stringstream sstr;
	sstr << x;
	return sstr.str();
}

static
bool close(double x, double y, double tolerance = 1e-4){
	return std::fabs(x - y) < tolerance;
}

void run_tests(){

	// Defaults
	{
		PolarODIM odim;
		DRAIN_TEST("default: not set", expectFalse, odim.isSet());
		DRAIN_TEST("default: empty quantity", expectTrue, odim.quantity.empty());
		DRAIN_TEST("default: undefined gain", expectEqual, odim.scaling.scale, 0.0);
	}

	Hi5Tree h5;
	hi5::Reader::readFile(getTestDataFile("volume-small.h5"), h5);

	// Collect the attributes from the root down to a data group (/what, /dataset1/where, /dataset1/data2/what, etc.)
	PolarODIM odim;
	DataTools::getAttributes(h5, ODIMPath("/dataset1/data2"), odim, true);

	DRAIN_TEST("odim: object", expectEqual, odim.object, "PVOL");
	DRAIN_TEST("odim: quantity", expectEqual, odim.quantity, "DBZH");
	DRAIN_TEST("odim: source", expectEqual, odim.source, "WMO:02870,RAD:FI47,PLC:Utajärvi,NOD:fiuta");
	DRAIN_TEST("odim: date and time", expectEqual, odim.date + odim.time, "20140827090000");
	DRAIN_TEST("odim: type", expectEqual, odim.type, "C");
	DRAIN_TEST("odim: gain", expectEqual, odim.scaling.scale, 0.01);
	DRAIN_TEST("odim: offset", expectEqual, odim.scaling.offset, -327.68);
	DRAIN_TEST("odim: nodata", expectEqual, odim.nodata, 65535.0);
	DRAIN_TEST("odim: undetect", expectEqual, odim.undetect, 0.0);
	DRAIN_TEST("odim: nbins", expectEqual, odim.area.width, 500);
	DRAIN_TEST("odim: nrays", expectEqual, odim.area.height, 360);
	DRAIN_TEST("odim: rscale", expectEqual, odim.rscale, 500.0);
	DRAIN_TEST("odim: rstart", expectEqual, odim.rstart, 0.0);
	DRAIN_TEST("odim: elangle", expectEqual, odim.elangle, 0.3);
	DRAIN_TEST("odim: is set", expectTrue, odim.isSet());
	DRAIN_TEST("odim: max range", expectEqual, odim.getMaxRange(), 250000.0);
	DRAIN_TEST("odim: Nyquist velocity", expectTrue, close(odim.getNyquist(), 7.595, 0.001));

	// Scaling of the stored values
	DRAIN_TEST("scaling: stored 32970", expectTrue, close(odim.scaling.fwd(32970), 2.02));
	DRAIN_TEST("scaling: inverse", expectTrue, close(odim.scaling.inv(2.02), 32970, 0.5));

	// A different data group of the same volume: the dataset level metadata come from another dataset
	PolarODIM odim3;
	DataTools::getAttributes(h5, ODIMPath("/dataset3/data2"), odim3, true);
	DRAIN_TEST("dataset3: elangle", expectEqual, odim3.elangle, 1.5);
	DRAIN_TEST("dataset3: quantity", expectEqual, odim3.quantity, odim.quantity);

	// Copying
	PolarODIM copy(odim);
	DRAIN_TEST("copy: quantity", expectEqual, copy.quantity, "DBZH");
	DRAIN_TEST("copy: nbins", expectEqual, copy.area.width, 500);
	DRAIN_TEST("copy: elangle", expectEqual, copy.elangle, 0.3);
	copy.elangle = 5.0;
	DRAIN_TEST("copy: independent of the original", expectEqual, odim.elangle, 0.3);

	// Encoding part, slicing to the base class
	EncodingODIM encoding = odim;
	DRAIN_TEST("encoding: type", expectEqual, encoding.type, "C");
	DRAIN_TEST("encoding: gain", expectEqual, encoding.scaling.scale, 0.01);
	DRAIN_TEST("encoding: nodata", expectEqual, encoding.nodata, 65535.0);
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	if (argc == 1){
		std::cout << "Collects ODIM attributes of a data group of an ODIM HDF5 file\n";
		std::cout << "Usage:   " << argv[0] << " test\n";
		std::cout << "         " << argv[0] << " <input.h5> [<path>]\n";
		std::cout << "Example: " << argv[0] << ' ' << getTestDataFile("volume-small.h5") << " /dataset1/data2\n";
		return 1;
	}

	Hi5Tree h5;
	hi5::Reader::readFile(argv[1], h5);

	PolarODIM odim;
	DataTools::getAttributes(h5, ODIMPath(argc > 2 ? argv[2] : "/dataset1/data1"), odim, true);
	std::cout << odim << '\n';

	return 0;
}
