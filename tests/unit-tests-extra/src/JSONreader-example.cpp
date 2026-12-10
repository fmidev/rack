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

REQUIRE: drain/{Caster,Castable,Log,Sprinter,StringTools,RegExp,TextStyleVT100,TypeUtils,Variable,VariableBase}.cpp
REQUIRE: drain/util/{JSON,FileInfo,TextReader}.cpp

pikamake.sh drain/examples/JSON-example.cpp

g + + -I. drain/examples/JSON-example.cpp drain/util/{JSON,JSONwriter,Caster,Castable,Log,Sprinter,StringTools,RegExp,TextReader,Variable}.cpp -o JSON-example

 */
//#include <fstream>
#include <vector>
#include <list>
#include <set>

#include <iostream>

#include <drain/TypeUtils.h>

#include <drain/util/JSON.h>


void demo(const std::string & arg){
	drain::Variable v;
	drain::JSON::readValue(arg, v);
	std::cout << arg << "\n  => ";
	v.info(std::cout);
	std::cout << "\n";
}

// CHECKED 2023/01
int main(int argc, char **argv){

	if (argc <= 1){
		std::cout << "JSON value reading demo (ie. not the whole tree). Use quotes for strings containing spaces.\n";
		std::cout << "Limitations: drain::Variable supports arrays of base types only, not arrays of strings or arrays of arrays.\n";
		std::cout << "Limitations: boolean array values must be strictly 'false' or 'true'.\n";  // Uses Type::guessType(value);
		std::cout << "Usage:\n  "  << argv[0] << " <value1> [<value2> <value3> ...] \n";  //
		std::cout << "Example (JSON compliant):\n  " << argv[0] << " 123 12.345 1.23e+3 true false True '[12, 345]' '[0.7, 1.2, 3.45]' '\"123.45\"'   '\"test string\"'  " << std::endl;
		std::cout << "Example (JSON lenient):\n  " << argv[0] << " '[true,false , true]' '[true,False,truE]' false,true '[true, 123, 456.789]' '[0, true, 456]'"  << std::endl;
		std::cout << "Example:\n  " << argv[0] << " '[1.23, \"456\"]'  123.0abc abc 'test string'" << std::endl;
		return 1;
	}

	for (int i = 1; i < argc; ++i) {
		// std::cout << "guess: " << drain::Type::guessType(argv[i]).name() << '\n';
		demo(argv[i]);
	}

	return 0;

}

