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
  # RE QUIRE: drain/util/{Log,TextStyleVT100,Time}.cpp
  REQUIRE:  drain/{Caster,Castable,Log,RegExp,Sprinter,StringTools,TextStyleVT100,TypeUtils,Variable,VariableBase}.cpp
  REQUIRE:  drain/util/{JSON,FilePath,FileInfo,Output,Input,TextReader,Zarr}.cpp

 */

// #include <stdlib.h>
// #include <iostream>
// #include <filesystem>

#include <drain/util/FilePath.h>
#include <drain/util/Zarr.h>


/// Demonstrates usage of drain::Zarr class.
/**

 Oddities
 \code

 \endcode
*/





int main(int argc, char **argv){


	drain::Zarr3 z;
	z.chunk_grid_type = "regular";
	z.shape = {500,360};
	z.chunk_grid_shape = {4,5};

	drain::FilePath path("my_arr");
	// path.dir.debug();

	// std::filesystem::create_directory(path.str());

	// z.setDir(path);
	// z.writeAttributes();
	z.writeMetadata(path);  // Array conf

	/*
	std::ofstream(drain::FilePath(path, drain::Zarr3::ATTRIBUTE_PATH)) << "{}";   // optional
	std::ofstream ofst(drain::FilePath(path, drain::Zarr3::ARRAY_PATH));
	drain::Sprinter::toStream(ofst, z.getJSON(), drain::Sprinter::jsonLayout);
	*/


	switch (argc){
	case 4:
		// formatOut = argv[3];
		// no break
	case 3:
		// formatIn = argv[2];
		// no break
	case 2:
		// time.setTime(argv[1], formatIn);
		break;
	default:
		std::cout << "Formats given string. Use quotes if the strings contain spaces.\n";
		std::cout << "Usage:\n  "   << argv[0] << " <time-string> [<format-in>]  [<format-out>]\n";
		// std::cout << "Example:\n  " << argv[0] << " '" << time.str(formatIn) << "' '" << formatIn << "' '" << formatOut << "'" << std::endl;
	}


	return 0;
}
