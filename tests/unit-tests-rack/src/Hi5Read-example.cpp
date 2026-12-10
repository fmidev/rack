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
 *  Reading ODIM HDF5 files into a Hi5Tree. Test data: tests/data/static/volume-small.h5
 */

#include <cstring>
#include <iostream>
#include <sstream>

#include <drain/Log.h>
#include <drain/util/Test.h>

#include "hi5/Hi5.h"
#include "hi5/Hi5Read.h"
#include <hdf5.h>

#include "TestData.h"

using namespace rack;

template <class T>
std::string str(const T & x){
	std::stringstream sstr;
	sstr << x;
	return sstr.str();
}

/// Reads a small volume and checks the structure, attributes and data.
void run_tests(){

	const std::string filename = getTestDataFile("volume-small.h5");

	Hi5Tree h5;
	hi5::Reader::readFile(filename, h5);

	// Structure: 3 datasets and the three metadata groups
	DRAIN_TEST("root: number of groups", expectEqual, h5.getChildren().size(), 6);
	DRAIN_TEST("root: dataset1", expectTrue, h5.hasPath(ODIMPath("/dataset1")));
	DRAIN_TEST("root: dataset3", expectTrue, h5.hasPath(ODIMPath("/dataset3")));
	DRAIN_TEST("root: no dataset4", expectFalse, h5.hasPath(ODIMPath("/dataset4")));
	DRAIN_TEST("root: what", expectTrue, h5.hasPath(ODIMPath("/what")));
	DRAIN_TEST("root: where", expectTrue, h5.hasPath(ODIMPath("/where")));
	DRAIN_TEST("root: how", expectTrue, h5.hasPath(ODIMPath("/how")));
	DRAIN_TEST("dataset1: array path", expectTrue, h5.hasPath(ODIMPath("/dataset1/data2/data")));
	DRAIN_TEST("dataset1: two data groups", expectTrue, h5.hasPath(ODIMPath("/dataset1/data3/data")));
	DRAIN_TEST("dataset1: no third data group", expectFalse, h5.hasPath(ODIMPath("/dataset1/data4")));

	// Attributes
	DRAIN_TEST("root attribute: Conventions", expectEqual, h5.data.attributes["Conventions"].toStr(), "ODIM_H5/V2_1");

	const drain::VariableMap & what = h5(ODIMPath("what")).data.attributes;
	DRAIN_TEST("what: object", expectEqual, what["object"].toStr(), "PVOL");
	DRAIN_TEST("what: version", expectEqual, what["version"].toStr(), "H5rad 2.1");
	DRAIN_TEST("what: date", expectEqual, what["date"].toStr(), "20140827");
	DRAIN_TEST("what: time", expectEqual, what["time"].toStr(), "090000");
	DRAIN_TEST("what: source", expectEqual, what["source"].toStr(), "WMO:02870,RAD:FI47,PLC:Utajärvi,NOD:fiuta");

	const drain::VariableMap & where1 = h5(ODIMPath("dataset1/where")).data.attributes;
	DRAIN_TEST("dataset1/where: elangle", expectEqual, where1["elangle"].toStr(), "0.3");
	DRAIN_TEST("dataset1/where: nbins", expectEqual, (int)where1["nbins"], 500);
	DRAIN_TEST("dataset1/where: nrays", expectEqual, (int)where1["nrays"], 360);
	DRAIN_TEST("dataset1/where: rscale", expectEqual, (int)where1["rscale"], 500);
	DRAIN_TEST("dataset1/where: a1gate", expectEqual, (int)where1["a1gate"], 137);

	DRAIN_TEST("dataset2/where: elangle", expectEqual, h5(ODIMPath("dataset2/where")).data.attributes["elangle"].toStr(), "0.7");
	DRAIN_TEST("dataset3/where: elangle", expectEqual, h5(ODIMPath("dataset3/where")).data.attributes["elangle"].toStr(), "1.5");
	DRAIN_TEST("dataset1/what: product", expectEqual, h5(ODIMPath("dataset1/what")).data.attributes["product"].toStr(), "SCAN");

	const drain::VariableMap & what12 = h5(ODIMPath("dataset1/data2/what")).data.attributes;
	DRAIN_TEST("data2/what: quantity", expectEqual, what12["quantity"].toStr(), "DBZH");
	DRAIN_TEST("data2/what: gain", expectEqual, (double)what12["gain"], 0.01);
	DRAIN_TEST("data2/what: offset", expectEqual, (double)what12["offset"], -327.68);
	DRAIN_TEST("data2/what: nodata", expectEqual, (int)what12["nodata"], 65535);
	DRAIN_TEST("data2/what: undetect", expectEqual, (int)what12["undetect"], 0);

	// Data array
	const drain::image::Image & image = h5(ODIMPath("dataset1/data2/data")).data.image;
	DRAIN_TEST("array: not empty", expectFalse, image.isEmpty());
	DRAIN_TEST("array: width (bins)", expectEqual, image.getWidth(), 500);
	DRAIN_TEST("array: height (rays)", expectEqual, image.getHeight(), 360);
	DRAIN_TEST("array: type", expectTrue, image.getType() == typeid(unsigned short));
	DRAIN_TEST("array: pixel (0,0)", expectEqual, image.get<int>(0, 0), 32970);
	DRAIN_TEST("array: pixel (10,10)", expectEqual, image.get<int>(10, 10), 0);
	DRAIN_TEST("array: pixel (499,359)", expectEqual, image.get<int>(499, 359), 33587);

	// Metadata groups have no image data
	DRAIN_TEST("group: no image", expectTrue, h5(ODIMPath("dataset1/where")).data.image.isEmpty());

	// KNOWN LIMITATION: the attributes of datasets (arrays), like CLASS and IMAGE_VERSION in the file,
	// are not read (see "TODO: read attributes" in Hi5Read.cpp). This records the current behaviour.
	DRAIN_TEST("array: attributes not read (known limitation)", expectTrue, h5(ODIMPath("dataset1/data2/data")).data.attributes.empty());

	// Reading attributes only
	{
		Hi5Tree attributesOnly;
		hi5::Reader::readFile(filename, attributesOnly, hi5::Reader::ATTRIBUTES);
		DRAIN_TEST("attributes mode: object", expectEqual, attributesOnly(ODIMPath("what")).data.attributes["object"].toStr(), "PVOL");
		DRAIN_TEST("attributes mode: no image data", expectTrue, attributesOnly(ODIMPath("dataset1/data2/data")).data.image.isEmpty());
	}

	// Missing file
	{
		// Suppress the HDF5 library's own error stack dump
		H5Eset_auto(H5E_DEFAULT, NULL, NULL);
		bool thrown = false;
		try {
			Hi5Tree missing;
			hi5::Reader::readFile("no-such-file.h5", missing);
		}
		catch (const std::exception & e){
			thrown = true;
		}
		DRAIN_TEST("missing file: exception", expectTrue, thrown);
	}
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	if (argc == 1){
		std::cout << "Reads an ODIM HDF5 file and prints its contents\n";
		std::cout << "Usage:   " << argv[0] << " test\n";
		std::cout << "         " << argv[0] << " <input.h5>\n";
		std::cout << "Example: " << argv[0] << ' ' << getTestDataFile("volume-small.h5") << '\n';
		return 1;
	}

	Hi5Tree h5;
	hi5::Reader::readFile(argv[1], h5);
	for (Hi5Tree::const_iterator it = h5.begin(); it != h5.end(); ++it){
		std::cout << it->first << ": " << it->second.getChildren().size() << " children, " << it->second.data.attributes << '\n';
	}

	return 0;
}
