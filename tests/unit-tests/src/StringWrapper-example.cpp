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
// ,TreeUtils
 REQUIRE: drain/{Caster,Castable,Log,FlexibleVariable,RegExp,Sprinter,StringTools,TextStyleVT100,TypeUtils,Variable,VariableBase}.cpp
 REQUIRE: drain/util/{FileInfo,StyleXML,TreeXML,XML}.cpp
 REQUIRE: drain/image/TreeXML-GDAL.cpp

 g+ + -I. drain/examples/TreeHTML-example.cpp drain/util/{Log,Caster,Castable,JSONwriter,StringTools,TreeXML,RegExp}.cpp    -o TreeHTML-example
 */
#include <iostream>
#include <cstring>
#include <sstream>

#include <drain/Log.h>
#include <drain/Converter.h>
#include <drain/StringWrapper.h>
#include <drain/Enum.h>
#include <drain/util/TreeXML.h>
#include <drain/util/Test.h>




enum Example {
	UNDEF=drain::XML::UNDEFINED,
	CIRCLE=16,
	RECTANGLE=17,
	ARC=18,
};

// #define DRAIN_ENUM_DICT(name) drain::Enum<name>::dict_t drain::Enum<name>::dict

namespace drain {

DRAIN_ENUM_DICT(Example) = {
		DRAIN_ENUM_ENTRY(Example, UNDEF),
		DRAIN_ENUM_ENTRY(Example, CIRCLE),
		DRAIN_ENUM_ENTRY(Example, RECTANGLE),
		DRAIN_ENUM_ENTRY(Example, ARC),
};


}

DRAIN_ENUM_OSTREAM(Example);



/// Checks StringWrapper: free strings and enum values (via the Enum dictionary)
void run_tests(){

	drain::StringWrapper<Example> wrapper;
	DRAIN_TEST("initially empty", expectEqual, std::string(wrapper), "");

	wrapper.set("Random");
	DRAIN_TEST("free string", expectEqual, std::string(wrapper), "Random");
	DRAIN_TEST("free string, compare operator", expectTrue, wrapper == "Random");

	wrapper.set(Example::RECTANGLE);
	DRAIN_TEST("enum value", expectEqual, std::string(wrapper), "RECTANGLE");
	DRAIN_TEST("enum value, compare operator", expectTrue, wrapper == "RECTANGLE");

	wrapper.set(Example::CIRCLE);
	DRAIN_TEST("another enum value", expectEqual, std::string(wrapper), "CIRCLE");

	wrapper.set(Example::UNDEF);
	DRAIN_TEST("enum UNDEF", expectEqual, std::string(wrapper), "UNDEF");

	std::stringstream sstr;
	wrapper.set(Example::ARC);
	sstr << wrapper;
	DRAIN_TEST("ostream", expectEqual, sstr.str(), "ARC");
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}


	drain::StringWrapper<Example> wrapper;

	wrapper.set("Random");
	std::cout << wrapper << std::endl;

	wrapper.set(Example::RECTANGLE);
	std::cout << wrapper << std::endl;

	/*
	if (argc==1){
		cerr << "Usage:   " << argv[0] << " <keychars> <sample-string>  <key>=<value> <key2>=<value2> ..." << endl;
		cerr << "Example: " << argv[0] << " '[a-zA-Z0-9]+'  'Hello, ${e} and ${pi}! My name is ${x}.'  e=world  x=test" << endl;
		return 1;
	}
	*/

	return 0;

}
