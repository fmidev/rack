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
   REQUIRE:  drain/{Caster,Castable,FlexibleVariable,Log,Reference,RegExp,Sprinter,StringTools,TextStyleVT100,TypeUtils,Variable,VariableBase}.cpp
   REQUIRE:  drain/util/{FileInfo,FilePath,JSON,StyleXML,TextReader,TreeHTML,TreeXML,XML}.cpp

	g ++ -I. drain/examples/Variable-example.cpp  drain/util/{Caster,Castable,JSONwriter,RegExp,StringTools,TypeUtils,Variable}.cpp -o Variable-example
 */
#include <iostream>
#include <string>

#include <drain/TypeName.h>
#include <drain/Type.h>
#include <drain/TypeUtils.h>
// #include <drain/Variable.h>
#include <drain/util/VariableMap.h>
#include <drain/util/Test.h>
#include <cstring>

template <class S, class T>
void demo(const T & value){

	std::cout << "Input " << value << " [" << drain::Type::getTypeChar(typeid(T));
	std::cout << "] => Variable [" << drain::Type::getTypeChar(typeid(S)) << "] -> ";
	std::cout << drain::Type::getTypeChar(typeid(T)) << '\n';

	drain::Variable v(typeid(S));
	//std::cout << "Variable: \n";
	//v.toJSON(std::cout, '\n');
	v = value;
	std::cout << "Variable: \n";
	//v.toJSON(std::cout, '\n');
	//std::cout.width(5);
	std::cout.precision(8);
	v.info(std::cout);

	T x = v;
	std::cout << "Restored: " << x << '\n';
	std::cout << '\n';

	//exit(-1);
}

/// Checks of Variable and VariableMap: assignment, appending, type conversions, maps.
void run_tests(){

	{
		drain::VariableMap m;
		m["first"]  = 2.0/3.0;
		m["second"] = "Kako";
		m["third"]  = {3, 33};
		m["fourth"] = {'e','t','c'};
		DRAIN_TEST("map: size", expectEqual, m.size(), 4);
		DRAIN_TEST("map: string", expectEqual, m["second"].toStr(), "Kako");
		DRAIN_TEST("map: int array", expectEqual, m["third"].toStr(), "3,33");
		DRAIN_TEST("map: array size", expectEqual, m["third"].getElementCount(), 2);
		DRAIN_TEST("map: char array", expectEqual, m["fourth"].toStr(), "e,t,c");
		// REVISED: elements of a char array are quoted (earlier [e,t,c], not valid JSON), like std::vector<char> of Sprinter
		DRAIN_TEST_SSTR("map: json layout", m, "{\"first\":0.666667,\"fourth\":[\"e\",\"t\",\"c\"],\"second\":\"Kako\",\"third\":[3,33]}");

		drain::VariableMap m2;
		drain::SmartMapTools::setValue(m2, "first", 1.2345);
		drain::SmartMapTools::setValue(m2, "alue",  45678);
		m2["third"] = {1.0, 2.34, 5.678};
		DRAIN_TEST("map2: size", expectEqual, m2.size(), 3);
		const std::map<std::string,drain::Variable> & stm = m;
		m2.importMap(stm);
		DRAIN_TEST("importMap: size", expectEqual, m2.size(), 5);
		DRAIN_TEST("importMap: overwritten", expectEqual, m2["first"].toStr(), m["first"].toStr());
		DRAIN_TEST("importMap: kept", expectEqual, m2["alue"].toStr(), "45678");
		DRAIN_TEST("importMap: array", expectEqual, m2["third"].toStr(), "3,33");
	}

	{
		drain::Variable v;
		DRAIN_TEST("empty: no type", expectFalse, v.isValid());
		v = 12.345678901234567890;
		DRAIN_TEST("double: type", expectTrue, v.getType() == typeid(double));
		// NOTE: conversion to string uses the default precision of 6 significant digits
		DRAIN_TEST("double: to string", expectEqual, std::string(v), "12.3457");

		drain::Variable v2(v);
		DRAIN_TEST("copy: type", expectTrue, v2.getType() == typeid(double));
		DRAIN_TEST("copy: value", expectEqual, (double)v2, (double)v);

		v.setType(typeid(std::string));
		DRAIN_TEST("setType(string): cleared", expectEqual, v.toStr(), "");
		v << "Hello" << "world" << "everybody!";
		DRAIN_TEST("append: default separator", expectEqual, v.toStr(), "Hello,world,everybody!");

		v.setInputSeparator('\0');
		v << 1.23f << 4.56 << "7.89";
		DRAIN_TEST("append: no separator", expectEqual, v.toStr(), "Hello,world,everybody!1.234.567.89");

		v.clear();
		v.setInputSeparator(',');
		v << 1.23f << 4.56 << "7.89";
		DRAIN_TEST("append: after clear", expectEqual, v.toStr(), "1.23,4.56,7.89");

		v2.setType(typeid(float));
		v2 = "0.1,0.2,0.3";
		DRAIN_TEST("float array from string: count", expectEqual, v2.getElementCount(), 3);
		DRAIN_TEST("float array: element", expectEqual, (float)v2.get<float>(1), 0.2f);
		v2 = v;
		DRAIN_TEST("assign Variable: values", expectEqual, v2.toStr(), "1.23,4.56,7.89");

		// Castable
		double d = 123.4567;
		drain::Castable castable(d);
		d = 123.456;
		v.setType(typeid(int));
		v = castable;
		DRAIN_TEST("from Castable: int", expectEqual, (int)v, 123);
	}

	// Round trips of the conversion demo()
	{
		drain::Variable b(typeid(bool));
		b = "true";
		DRAIN_TEST("bool from string", expectEqual, (bool)b, true);
		b = 0;
		DRAIN_TEST("bool from int", expectEqual, (bool)b, false);
		drain::Variable i(typeid(int));
		i = 7.8;
		DRAIN_TEST("int from double (truncated)", expectEqual, (int)i, 7);
		i = "42";
		DRAIN_TEST("int from string", expectEqual, (int)i, 42);
		drain::Variable s(typeid(std::string));
		s = 12;
		DRAIN_TEST("string from int", expectEqual, s.toStr(), "12");
		// REVISED: a bool is converted to "true" or "false" (earlier "1" or "0"), in assigning and appending
		s = true;
		DRAIN_TEST("string from bool", expectEqual, s.toStr(), "true");
		s.clear();
		s << false << true;
		DRAIN_TEST("string, bools appended", expectEqual, s.toStr(), "false,true");
		// REVISED: a char array holding "true" or "false" is equal to the corresponding bool (earlier, "true" != true)
		drain::Variable ca;
		ca = "true";
		DRAIN_TEST("char array 'true' == true", expectTrue, ca == true);
		DRAIN_TEST("char array 'true' != false", expectFalse, ca == false);
		ca = "false";
		DRAIN_TEST("char array 'false' == false", expectTrue, ca == false);
		DRAIN_TEST("char array 'false' != true", expectFalse, ca == true);
		ca = "1";
		DRAIN_TEST("char array '1' == true", expectTrue, ca == true);
		drain::Variable sb(typeid(std::string));
		sb = "true";
		DRAIN_TEST("std::string 'true' == true", expectTrue, sb == true);
		DRAIN_TEST("std::string 'true' as bool", expectTrue, (bool)sb);
		sb = "false";
		DRAIN_TEST("std::string 'false' as bool", expectFalse, (bool)sb);
		sb = "1";
		DRAIN_TEST("std::string '1' as bool", expectTrue, (bool)sb);
		drain::Variable cs;
		cs.setType(typeid(std::string));
		cs = std::string("x");
		DRAIN_TEST("string from string", expectEqual, cs.toStr(), "x");
	}
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	std::cout << "Variable map.\n";
	drain::VariableMap m;
	m["first"] = 2.0/3.0;
	std::cout << "Variable map Kako.\n";
	m["second"] = "Kako";
	std::cout << "Variable map.\n";
	m["third"] = {3, 33};
	std::cout << "Variable map q.\n";
	m["fourth"] = {'e','t','c'};


	std::cout << "Default output: " << m << '\n';
	drain::Sprinter::toStream(std::cout, m);
	std::cout << '\n';
	drain::Sprinter::toStream(std::cout, m, drain::Sprinter::jsonLayout);
	std::cout << '\n';
	drain::Sprinter::toStream(std::cout, m, drain::Sprinter::cppLayout);
	std::cout << '\n';

	// m["first"].toJSON();
	// m["second"].toJSON();
	std::cout << '\n';

	drain::VariableMap m2;
	/*
	for (drain::VariableMap::const_iterator it = m.begin(); it != m.end(); ++it){
		std::cout << '\t' << it->first << '=' << it->second  << '\n';
		m2.importEntry(it->first, it->second); //,
	}
	*/
	//const drain::SmartMap<drain::Variable> & sm = m;
	//m2.importMap(m);
	drain::SmartMapTools::setValue(m2, "first", 1.2345);
	drain::SmartMapTools::setValue(m2, "alue",  45678);
	m2["third"] = {1.0, 2.34, 5.678};
	std::cout << "m2:" << m2 << '\n';

	const std::map<std::string,drain::Variable> & stm = m;
	// drain::SmartMapTools::setValues(m2, stm);
	// m2.importMap(m);
	m2.importMap(stm);
	//drain::SmartMapTools::setValues(m2, m);
	for (drain::VariableMap::const_iterator it = m2.begin(); it != m2.end(); ++it){
		std::cout << '\t' << it->first << '=' << it->second  << '\n';
		//m2.importEntry(it->first, it->second); //,
	}
	//drain::SmartMapTools::setValues(m2, m);
	//m2 = m;
	std::cout << "m2:" << m2 << '\n';
	std::cout << '\n';

	return 0;

	if (argc > 1){

		for (int i=1; i<argc; ++i){

			const char *s = argv[i];
			std::cout << "Arg " << i << ":\t" << s;
			std::list<std::string> l;
			drain::StringTools::split(s, l, ",");
			std::cout << " (smells like [" << drain::Type::getTypeChar(drain::TypeUtils::guessArrayType(l)) << "]) \n\n";


			std::string str(s);
			int k = atoi(s);
			double d = atof(s);

			std::cout << "---------\n";
			std::cout << "Storage type: STRING\n";
			demo<std::string>(str);
			demo<std::string>(k);
			demo<std::string>(d);

			std::cout << "---------\n";
			std::cout << "Storage type: BOOL\n";
			demo<bool>(str);
			demo<bool>(k);
			demo<bool>(d);

			std::cout << "---------\n";
			std::cout << "Storage type: INT\n";
			demo<int>(str);
			demo<int>(k);
			demo<int>(d);

			std::cout << "---------\n";
			std::cout << "Storage type: DOUBLE\n";
			demo<double>(str);
			demo<double>(k);
			demo<double>(d);

		}

		return 0;
	}


	/// HELP
	std::cout << "Demonstrates storing values to Castables and Referencers.\n";
	std::cout << "Usage:\n  "   << argv[0] << " <input1> <input2> ... ]\n";
	std::cout << "Example:\n  " << argv[0] << " 123.45  456.678E+12  Åland ... ]\n";

	//drain::Variable v; // (typeid(double));

	std::cout << "Initialization without setting type.\n";
	drain::Variable v;
	v.toStream(std::cout);
	v.info(std::cout); // Dumps information to stdout.

	std::cout << "Assign double. Type will be automatically set.\n";
	v = 12.345678901234567890;
	v.info(std::cout);
	std::cout << "Restore to str::string :\n";
	std::string x = v;
	std::cout << x;
	std::cout << "\n\n";

	std::cout << "Initialization with another Variable.\n";
	drain::Variable v2(v);  // Copy const. Type and value are copied.
	//v.toStream(std::cout);std::cout << "\n\n";
	v2 = v;                 // Assignment. Type is set, if initially unset.
	v2.info();
	std::cout << "\n\n";

	//std::cout << "Sets type to std::string (clears the contents, initializes with empty std::string.\n";
	std::cout << "Sets type to std::string (clears the contents, initializes with empty array.\n";
	v.setType(typeid(std::string));
	v.info();
	std::cout << "\n\n";

	std::cout << "Append with default inputSeparator ','\n";
	v << "Hello" << "world" << "everybody!"; // Now appends with separator ",".
	v.info(); // "Hello,world"
	std::cout << "\n\n";

	std::cout << "Append further, now without inputSeparator\n";
	v.setInputSeparator('\0');
	v << 1.23f << 4.56 << "7.89";
	//v.setSeparator(',');
	v.info();  // Contents: "Hello,world1.234.566.789"
	std::cout << "\n\n";

	//return 1;

	std::cout << "Clear, set inputSeparator(,) and re-assign:";
	v.clear(); // Type is still std::string.
	v.setInputSeparator(',');
	v << 1.23f << 4.56 << "7.89"; // Now appends as std::strings, with separator ",".
	v.info();  // Contents: "1.23,4.56,7.89"
	std::cout << "\n\n";

	std::cout << "Assignment to another Variable.\n";
	v2.setType(typeid(float));
	v2 = "0.1,0.2,0.3";
	v2.info();  // Contents: 1.23, 4.56, 7.89
	std::cout << "\n\n";
	v2 = v;
	v2.info();  // Contents: 1.23, 4.56, 7.89
	std::cout << "\n\n";


	std::cout << "Assignment from a Castable.\n";
	double d = 123.4567;
	drain::Castable castable(d);
	d = 123.456;
	v.setType(typeid(int));
	v = castable;
	v.info();  // Contents: 1.23, 4.56, 7.89
	std::cout << "\n\n";

	std::cout << "Convert type to int.\n";
	v.setType(typeid(int));
	v.info();
	std::cout << "\n\n";


	/*
	v.clear();
	v.setType(typeid(std::string));
	v = "123.456";
	double x2 = v;
	std::cout << "x2 " << x2 << '\n';
	x2 = v;
	std::cout << "x2 " << x2 << "\n\n";

	std::vector<int> vect;
	drain::Variable("0,1,2,3", typeid(float)).toSequence(vect);

	std::cout << "init  " << drain::Variable({0.1, 2.3, 4.56}) << "\n";
	std::cout << "initL " << drain::Variable({0.1, 2.3, 4.56}, typeid(long int)) << "\n";
	std::cout << "init= " << (drain::Variable() = {0.1, 2.3, 4.56}) << "\n";
	*/

	return 0;
}
