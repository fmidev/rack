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



int main(int argc, char **argv){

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


