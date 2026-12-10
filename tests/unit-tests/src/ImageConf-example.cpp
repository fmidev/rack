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
REQUIRE: drain/{Caster,Castable,FlexibleVariable,Log,RegExp,Sprinter,StringTools,TextStyleVT100,TypeUtils,Variable,VariableBase}.cpp
REQUIRE: drain/util/FlagBase.cpp
REQUIRE: drain/image/{Geometry,CoordinatePolicy}.cpp

// RegExp,
  g ++ -I. drain/examples/ImageConf-example.cpp    -o ImageConf-example

 */

#include <iostream>
#include <vector>
#include <list>
#include <limits>
#include <sstream>


#include <stdlib.h>

#include <drain/image/ImageLike.h>
#include <drain/util/VariableMap.h>
#include <drain/util/ValueScaling.h>
#include <drain/util/Test.h>
#include <cstring>



/// Image configuration members linked to a variable map (the way Rack exposes image properties).
void run_tests(){

	drain::image::ImageConf conf;
	conf.setGeometry(100,200,3);
	DRAIN_TEST("geometry: width", expectEqual, conf.area.width, 100);
	DRAIN_TEST("geometry: height", expectEqual, conf.area.height, 200);
	DRAIN_TEST("geometry: channels", expectEqual, conf.getChannelCount(), 3);

	drain::FlexVariableMap map;
	map["width"].link(conf.area.width);
	map["scale"].link(conf.scale);
	map["policy"].link(conf.coordinatePolicy.tuple());
	map["type"] = std::string("test");
	map["coeff"] = 123.456;
	map["new"];

	DRAIN_TEST("map: size", expectEqual, map.size(), 6);
	DRAIN_TEST("linked width", expectEqual, (int)map["width"], 100);
	DRAIN_TEST("linked policy: 4 elements", expectEqual, map["policy"].getElementCount(), 4);
	DRAIN_TEST("linked policy: default", expectEqual, map["policy"].toStr(), "1,1,1,1");
	DRAIN_TEST("internal string", expectEqual, map["type"].toStr(), "test");
	DRAIN_TEST("internal double", expectEqual, (double)map["coeff"], 123.456);
	DRAIN_TEST("entry without value: no elements", expectEqual, map["new"].getElementCount(), 0);
	DRAIN_TEST_SSTR("map as JSON", map, "{\"coeff\":123.456,\"new\":null,\"policy\":[1,1,1,1],\"scale\":1,\"type\":\"test\",\"width\":100}");

	// Assignment through the map changes the configuration, and vice versa
	map["width"] = 321;
	DRAIN_TEST("assign to link: configuration modified", expectEqual, conf.area.width, 321);
	conf.setGeometry(10,20,1);
	DRAIN_TEST("configuration modified: link follows", expectEqual, (int)map["width"], 10);
	map["scale"] = 0.5;
	DRAIN_TEST("assign scale", expectEqual, conf.scale, 0.5);
	DRAIN_TEST("map follows scale", expectEqual, (double)map["scale"], 0.5);
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	if (argc < 2){
		std::cout << "Image test.";
		std::cout << "Usage:\n";
		std::cout << '\t' << argv[0] << " <file> \n";
		std::cout << "Example:\n " << argv[0] << " *.png" << std::endl;
		// return 1;
	}


	//const drain::image::AreaGeometryStruct & g = geom.getAreaGeometryStruct();


	drain::image::ImageConf conf;
	conf.setGeometry(100,200,3);

	drain::FlexVariableMap map;

	/// Links (drain::Referencer type)
	map["width"].link(conf.area.width);
	map["scale"].link(conf.scale);
	map["policy"].link(conf.coordinatePolicy.tuple());

	map["type"] = std::string("test");
	map["coeff"] = 123.456;
	map["new"];



	std::cout << "map: " << map << '\n';

	//map.toJSON(std::cout, 2);

	//map["type"].toJSON(std::cout, '\n');

	std::cout << '\n';




  return 0;

}


