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
  REQUIRE: drain/util/{Caster,Log,RegExp,Sprinter,TextStyleVT100,TypeUtils}.cpp

g++ -I. drain/examples/Caster-example.cpp drain/util/{Caster,RegExp}.cpp -o Caster-example
 */
#include <iostream>

#include <drain/Caster.h>
#include <drain/util/Test.h>
#include <cstring>


using namespace std;
//using namespace drain;


template <class T>
void retrieve(const drain::Caster & c, ostream & ostr = cout){
	ostr << "  " << drain::Type::getTypeChar(typeid(T)) << " = '";
	ostr.precision(15);
	ostr << c.get<T>() << "'";
	ostr << endl;
}


void retrieveAllTypes(const drain::Caster & c, std::ostream & ostr = std::cout){

	ostr << "Caster value = '";
	c.toOStream(ostr);
	ostr << "' [" << drain::Type::getTypeChar(c.getType()) << ']';
	ostr << ", retrieved (casted) output values:\n";

	retrieve<int>(c);
	retrieve<unsigned short>(c);
	retrieve<char>(c);
	retrieve<unsigned char>(c);
	retrieve<bool>(c);
	retrieve<float>(c);
	retrieve<double>(c);
	retrieve<std::string>(c);

	std::cout << '\n';
}

/// Store and retrieve a value, traversing 7 basic types and std::string
template <class T>
//void traverseAll(drain::Caster & c, void *p, const T & value){
void traverseAll(const T & value){

	std::cout << "Source value = '" << value << "', type = [" << drain::Type::getTypeChar(typeid(T)) << "]\n";

	drain::Caster caster;

	char buffer[sizeof(double)]; // maximal required size for a scalar variable
	caster.link(buffer);

	static const size_t TYPE_COUNT(8);
	static const std::type_info *types[TYPE_COUNT] = {
			&typeid(int),
			&typeid(unsigned short),
			&typeid(char),
			&typeid(unsigned char),
			&typeid(bool),
			&typeid(float),
			&typeid(double),
			&typeid(void),
	};



	/// Basic types
	for (size_t i = 0; i < TYPE_COUNT; ++i) {
		const std::type_info & t = *types[i];
		caster.setType(t);
		try {
			caster.put(value);
		} catch (const exception & e) {
			std::cerr << e.what() << std::endl;
			std::cerr << " => Caster::put() failed" << std::endl;
		}

		//cout << "Stored value='" << value << "' as type [" << getTypeName(t) << "]\n";
		retrieveAllTypes(caster);
	}

	/// String
	std::string s;
	caster.link(s);
	//caster.setType(typeid(string));
	caster.put(value);
	retrieveAllTypes(caster);

	/// Caster
	std::cout << "# Caster: " << std::endl;
	double d = 0.1234;
	drain::Caster c2;
	c2.link(d);
	c2.put(value);
	caster.link(c2);
	retrieveAllTypes(caster);
	cout << '\n';

}


/*
    Note: traverseAll(caster, buffer, ...) could be just
    traverseAll(...){
      caster.link(buffer);
      caster.link(s);
      caster.link(c2);
 */

/// Checks of storing values to a Caster (linked to a buffer, string or another Caster) and retrieving them as other types.
void run_tests(){

	char buffer[sizeof(double)];
	drain::Caster caster;
	caster.link(buffer);

	caster.setType(typeid(int));
	caster.put(12345);
	DRAIN_TEST("int: get<int>", expectEqual, caster.get<int>(), 12345);
	DRAIN_TEST("int: get<double>", expectEqual, caster.get<double>(), 12345.0);
	DRAIN_TEST("int: get<string>", expectEqual, caster.get<std::string>(), "12345");
	DRAIN_TEST("int: get<bool>", expectEqual, caster.get<bool>(), true);
	DRAIN_TEST("int: type", expectTrue, caster.getType() == typeid(int));

	caster.put(0);
	DRAIN_TEST("int 0: get<bool>", expectEqual, caster.get<bool>(), false);

	caster.put(-0.7);
	DRAIN_TEST("int <- double: truncated", expectEqual, caster.get<int>(), 0);
	caster.put(3.99);
	DRAIN_TEST("int <- double 3.99: truncated", expectEqual, caster.get<int>(), 3);

	caster.put("678");
	DRAIN_TEST("int <- char array", expectEqual, caster.get<int>(), 678);
	caster.put(std::string("-9"));
	DRAIN_TEST("int <- std::string", expectEqual, caster.get<int>(), -9);

	caster.setType(typeid(double));
	caster.put(-0.2191);
	DRAIN_TEST("double: get<double>", expectEqual, caster.get<double>(), -0.2191);
	DRAIN_TEST("double: get<float>", expectEqual, caster.get<float>(), -0.2191f);
	DRAIN_TEST("double: get<int>", expectEqual, caster.get<int>(), 0);
	DRAIN_TEST("double: get<string>", expectEqual, caster.get<std::string>(), "-0.2191");

	caster.setType(typeid(float));
	caster.put(true);
	DRAIN_TEST("float <- bool", expectEqual, caster.get<float>(), 1.0f);

	caster.setType(typeid(unsigned char));
	caster.put(65);
	DRAIN_TEST("unsigned char: get<int>", expectEqual, caster.get<int>(), 65);

	caster.setType(typeid(char));
	caster.put('a');
	DRAIN_TEST("char: get<int>", expectEqual, caster.get<int>(), 97);
	DRAIN_TEST("char: get<char>", expectEqual, caster.get<char>(), 'a');

	caster.setType(typeid(bool));
	caster.put(true);
	DRAIN_TEST("bool: get<bool>", expectEqual, caster.get<bool>(), true);
	DRAIN_TEST("bool: get<string>", expectEqual, caster.get<std::string>(), "true");
	caster.put("false");
	DRAIN_TEST("bool <- \"false\"", expectEqual, caster.get<bool>(), false);

	// String target
	std::string s;
	caster.link(s);
	caster.put(12345);
	DRAIN_TEST("string <- int", expectEqual, s, "12345");
	DRAIN_TEST("string: get<int>", expectEqual, caster.get<int>(), 12345);
	caster.put("Hello, world!");
	DRAIN_TEST("string <- char array", expectEqual, s, "Hello, world!");
	caster.put(true);
	// REVISED: a bool put to a string gives "true", like get<string>() of a bool target (earlier "1")
	DRAIN_TEST("string <- bool", expectEqual, s, "true");

	// Caster linked to another Caster
	double d = 0.1234;
	drain::Caster c2;
	c2.link(d);
	c2.put(45);
	DRAIN_TEST("c2: target", expectEqual, d, 45.0);
	caster.link(c2);
	DRAIN_TEST("linked to Caster: type", expectTrue, caster.getType() == typeid(double));
	DRAIN_TEST("linked to Caster: value", expectEqual, caster.get<int>(), 45);
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	if (argc==1){
		std::cout << "Usage: " << argv[0] << "<value> [<value2> <value3> ...]\n";
		std::cout << "Example:\n  " << argv[0] << " 0 67 123.456 true 'Hello, world!' \n";

		std::cout << "Native examples:\n\n";
		traverseAll(12345);
		traverseAll('a');
		traverseAll(true);
		traverseAll(-0.2191);
		traverseAll("Hello, world!");

		return 0;
	}
	else {
		for (int i = 1; i < argc; ++i) {
			traverseAll(argv[i]);
		}
	}

	return 0;
}
