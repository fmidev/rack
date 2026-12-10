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
 *  Writing ODIM HDF5 files from a Hi5Tree. The files are written in the current directory (out/ in "make tests"),
 *  read back and removed.
 */

#include <cstdio>
#include <cstring>
#include <iostream>
#include <sstream>

#include <drain/Log.h>
#include <drain/util/Test.h>

#include "hi5/Hi5.h"
#include "hi5/Hi5Read.h"
#include "hi5/Hi5Write.h"

#include "TestData.h"

using namespace rack;

/// Writes a tree to a file, reads it back and removes the file.
static
void roundTrip(const Hi5Tree & src, Hi5Tree & dst, const std::string & filename){
	hi5::Writer::writeFile(filename, src);
	hi5::Reader::readFile(filename, dst);
	std::remove(filename.c_str());
}

/// Sum of the pixel values
static
double sum(const drain::image::Image & image){
	double s = 0.0;
	for (int j = 0; j < image.getHeight(); ++j){
		for (int i = 0; i < image.getWidth(); ++i){
			s += image.get<double>(i, j);
		}
	}
	return s;
}

void run_tests(){

	// A tree built from scratch
	{
		Hi5Tree h5;
		h5.data.attributes["test"] = 12345;
		h5(ODIMPath("group1")).data.attributes["testInt"] = 123456789;
		h5(ODIMPath("group1")).data.attributes["testString"] = "Hello, world!";
		h5(ODIMPath("group1")).data.attributes["testDouble"] = 0.1234567890;

		drain::image::Image & bytes = h5(ODIMPath("group1/data")).data.image;
		bytes.setType<unsigned char>();
		bytes.setGeometry(6, 4);
		bytes.fill(7);
		bytes.put(2, 1, 200);

		drain::image::Image & shorts = h5(ODIMPath("group2/data")).data.image;
		shorts.setType<unsigned short>();
		shorts.setGeometry(3, 2);
		shorts.fill(1000);
		shorts.put(2, 1, 65535);

		Hi5Tree result;
		roundTrip(h5, result, "Hi5Write-example-1.h5");

		DRAIN_TEST("scratch: root attribute", expectEqual, (int)result.data.attributes["test"], 12345);
		DRAIN_TEST("scratch: group attribute, int", expectEqual, (int)result(ODIMPath("group1")).data.attributes["testInt"], 123456789);
		DRAIN_TEST("scratch: group attribute, string", expectEqual, result(ODIMPath("group1")).data.attributes["testString"].toStr(), "Hello, world!");
		DRAIN_TEST("scratch: group attribute, double", expectEqual, (double)result(ODIMPath("group1")).data.attributes["testDouble"], 0.123456789);

		const drain::image::Image & rb = result(ODIMPath("group1/data")).data.image;
		DRAIN_TEST("scratch: bytes, width", expectEqual, rb.getWidth(), 6);
		DRAIN_TEST("scratch: bytes, height", expectEqual, rb.getHeight(), 4);
		DRAIN_TEST("scratch: bytes, type", expectTrue, rb.getType() == typeid(unsigned char));
		DRAIN_TEST("scratch: bytes, background", expectEqual, rb.get<int>(0, 0), 7);
		DRAIN_TEST("scratch: bytes, pixel", expectEqual, rb.get<int>(2, 1), 200);
		DRAIN_TEST("scratch: bytes, sum", expectEqual, sum(rb), 23.0*7 + 200);

		const drain::image::Image & rs = result(ODIMPath("group2/data")).data.image;
		DRAIN_TEST("scratch: shorts, width", expectEqual, rs.getWidth(), 3);
		DRAIN_TEST("scratch: shorts, height", expectEqual, rs.getHeight(), 2);
		DRAIN_TEST("scratch: shorts, type", expectTrue, rs.getType() == typeid(unsigned short));
		DRAIN_TEST("scratch: shorts, max value", expectEqual, rs.get<int>(2, 1), 65535);

		// KNOWN LIMITATION: attributes of datasets (arrays) are written but not read back,
		// see "TODO: read attributes" in Hi5Read.cpp. Records the current behaviour.
		h5(ODIMPath("group1/data")).data.attributes["testString"] = "dataset attribute";
		Hi5Tree result2;
		roundTrip(h5, result2, "Hi5Write-example-2.h5");
		DRAIN_TEST("scratch: dataset attribute not read back (known limitation)", expectTrue,
				result2(ODIMPath("group1/data")).data.attributes.empty());
	}

	// A real volume: copy and compare
	{
		Hi5Tree original;
		hi5::Reader::readFile(getTestDataFile("volume-small.h5"), original);

		Hi5Tree copy;
		roundTrip(original, copy, "Hi5Write-example-3.h5");

		DRAIN_TEST("volume: root groups", expectEqual, copy.getChildren().size(), original.getChildren().size());
		DRAIN_TEST("volume: source", expectEqual, copy(ODIMPath("what")).data.attributes["source"].toStr(),
				original(ODIMPath("what")).data.attributes["source"].toStr());
		DRAIN_TEST("volume: Conventions", expectEqual, copy.data.attributes["Conventions"].toStr(), "ODIM_H5/V2_1");
		DRAIN_TEST("volume: elangle", expectEqual, copy(ODIMPath("dataset2/where")).data.attributes["elangle"].toStr(), "0.7");
		DRAIN_TEST("volume: gain", expectEqual, (double)copy(ODIMPath("dataset1/data2/what")).data.attributes["gain"], 0.01);

		const drain::image::Image & a = original(ODIMPath("dataset1/data2/data")).data.image;
		const drain::image::Image & b = copy(ODIMPath("dataset1/data2/data")).data.image;
		DRAIN_TEST("volume: array width", expectEqual, b.getWidth(), a.getWidth());
		DRAIN_TEST("volume: array height", expectEqual, b.getHeight(), a.getHeight());
		DRAIN_TEST("volume: array type", expectTrue, b.getType() == a.getType());
		DRAIN_TEST("volume: array contents", expectEqual, sum(b), sum(a));
	}
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	if (argc == 1){
		std::cout << "Writes a small ODIM-like HDF5 file\n";
		std::cout << "Usage:   " << argv[0] << " test\n";
		std::cout << "         " << argv[0] << " <output.h5>\n";
		return 1;
	}

	Hi5Tree h5;
	h5.data.attributes["test"] = 12345;
	h5(ODIMPath("group1")).data.attributes["testInt"] = 123456789;
	h5(ODIMPath("group1/data")).data.attributes["testString"] = "Hello, world!";
	h5(ODIMPath("group1/data")).data.image.setType<unsigned char>();
	h5(ODIMPath("group1/data")).data.image.setGeometry(640, 400);
	hi5::Writer::writeFile(argv[1], h5);

	return 0;
}
