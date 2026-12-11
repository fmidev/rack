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
#include <drain/util/Test.h>
#include <cstring>


void demo(const std::string & arg){
	drain::Variable v;
	drain::JSON::readValue(arg, v);
	std::cout << arg << "\n  => ";
	v.info(std::cout);
	std::cout << "\n";
}

// CHECKED 2023/01
/// Reads a JSON value to a Variable, and checks the type, element count and string form.
void check(const std::string & title, const std::string & arg, const std::type_info & type, size_t count, const std::string & str){
	drain::Variable v;
	drain::JSON::readValue(arg, v);
	DRAIN_TEST(title + ": type", expectTrue, v.getType() == type);
	DRAIN_TEST(title + ": element count", expectEqual, v.getElementCount(), count);
	DRAIN_TEST(title + ": value", expectEqual, v.toStr(), str);
}

/// Strings are stored as char arrays; the element count includes the terminating zero.
void checkString(const std::string & title, const std::string & arg, const std::string & str){
	drain::Variable v;
	drain::JSON::readValue(arg, v);
	DRAIN_TEST(title + ": is string", expectTrue, v.isString());
	DRAIN_TEST(title + ": value", expectEqual, v.toStr(), str);
}

void run_tests(){
	check("int", "123", typeid(int), 1, "123");
	check("double", "12.345", typeid(double), 1, "12.345");
	check("exponent", "1.23e+3", typeid(double), 1, "1230");
	check("true", "true", typeid(bool), 1, "true");
	check("false", "false", typeid(bool), 1, "false");
	check("int array", "[12, 345]", typeid(int), 2, "12,345");
	check("double array", "[0.7, 1.2, 3.45]", typeid(double), 3, "0.7,1.2,3.45");
	check("bool array", "[true,false , true]", typeid(bool), 3, "true,false,true");
	checkString("quoted number is a string", "\"123.45\"", "123.45");
	checkString("string", "\"test string\"", "test string");
	checkString("unquoted text", "abc", "abc");
	checkString("number followed by text", "123.0abc", "123.0abc");

	// Limitations (see the usage text): arrays of strings are not supported (an array with a string element becomes one string).
	// REVISED: in a mixed array, 'true' becomes 1 (earlier 0); and 'truE' is read as true (earlier false): bool words in any case.
	checkString("array of numbers and string: whole as string", "[1.23, \"456\"]", "1.23,\"456\"");
	check("mixed bool and numbers", "[true, 123, 456.789]", typeid(double), 3, "1,123,456.789");
	check("mixed number and bool", "[0, true, 456]", typeid(int), 3, "0,1,456");
	check("bool array, not strict case", "[true,False,truE]", typeid(bool), 3, "true,false,true");
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	if (argc <= 1){
		std::cout << "JSON value reading demo (ie. not the whole tree). Use quotes for strings containing spaces.\n";
		std::cout << "Limitations: drain::Variable supports arrays of base types only, not arrays of strings or arrays of arrays.\n";
		std::cout << "Limitations: arrays of strings are not supported. Bool words (true, false) are case-insensitive.\n";  // Uses Type::guessType(value);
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

