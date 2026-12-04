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
REQUIRE: drain/{Caster,Castable,Log,Reference,RegExp,Sprinter,StringTools,TypeUtils,TextStyleVT100,Variable,VariableBase}.cpp
REQUIRE: drain/util/{FileInfo,StringMapper,TextReader}.cpp
 QUIRE: drain/util/{FileInfo,JSON,StringMapper,TextReader}.cpp

g+s+ -I. drain/examples/StringMapper-example.cpp drain/util/{Caster,Castable,JSONwriter,RegExp,StringTools,StringMapper,Variable,Log}.cpp -o StringMapper-example
 */
#include <cmath>
#include <iostream>
#include <stdexcept>

#include <drain/util/StringMapper.h>
#include <drain/util/Test.h>

using namespace drain;

template <class T>
void compare(const std::string & str, const T & truth){

	std::cerr << ">" << str   << '\n';
	std::cerr << "<" << truth << '\n';
	if (str != truth){
		//std::cerr << "Test failed\n";
		throw std::runtime_error("Test failed");
		exit(-1);
	}
}

template <class T, class T2>
void test_format(const VariableFormatter<T> & formatter, const std::string & desc, const T2 & value, const std::string & fmt, const std::string & truth){
	std::stringstream sstr;
	formatter.formatValue(value, fmt, sstr);
	const std::string s = sstr.str();
	DRAIN_TEST(desc+": '"+fmt+"'", expectEqual, sstr.str(), truth);
	// std::cout << desc << '\n' << "-- value=" << value << '|' << fmt << " => " << s << std::endl;
	// compare(s, truth);
}


void run_tests(){

	StringMapper mapper;
	mapper.setValidChars("[a-zA-Z0-9][a-zA-Z0-9_:]*");

	const std::string s = "Hello, ${e} and ${pi}! My name is ${x}.";
	mapper.parse(s, true);

	//typedef std::map<std::string,double> float_map;
	typedef std::map<std::string,std::string> str_map;
	// map_t m;
	// float_map m;
	str_map m;

	m["sqrt2"]  = "1.41421356237309504880";
	m["exp"]    = "2.7182818284590452354";

	VariableFormatter<std::string> fmt;
	//VariableFormatter<double> fmt;

	const std::string sqrt2str = "1.41421356237309504880";

	m["e"]  = "2.718";  // M_E;
	m["pi"] = "3.1416"; // M_PI;

	DRAIN_CHECK(expectEqual, mapper.toStr(m, StringMapper::KEEP_MISSING_VARIABLE),   "Hello, 2.718 and 3.1416! My name is ${x}.");
	// compare(mapper.toStr(m, StringMapper::KEEP_MISSING_VARIABLE),   "Hello, 2.718 and 3.1416! My name is ${x}.");
	DRAIN_CHECK(expectEqual, mapper.toStr(m, StringMapper::REMOVE_MISSING_VARIABLE), "Hello, 2.718 and 3.1416! My name is .");
	// compare(mapper.toStr(m, StringMapper::REMOVE_MISSING_VARIABLE), "Hello, 2.718 and 3.1416! My name is .");

	// DRAIN_CHECK(expectEqual, mapper.toStr(m,StringMapper::KEEP_MISSING_VARIABLE), "");

	test_format(fmt, "Identity mapping (no formatting)", sqrt2str, "", sqrt2str);
	test_format(fmt, "First 5 chars", sqrt2str, ":0:5", "1.414");
	test_format(fmt, "3 chars after first 2 chars", sqrt2str, ":2:3", "414");
	test_format(fmt, "Fill and truncate", sqrt2str, "%05.1f", "001.4");
	test_format(fmt, "Round to integer and fill", sqrt2str, "%04d", "0001");

	// compare(mapper.toStr(m, StringMapper::KEEP_MISSING_VARIABLE), s);
	// drain::VariableFormatter<float_map::mapped_type> formatter;
	// m["sqrt2"]  = "1.41421356237309504880";
	// m["exp"]    = "2.7182818284590452354";

}


int main(int argc, char **argv){


	//drain::getLog().setVerbosity(LOG_DEBUG);
	drain::getLog().setVerbosity(LOG_INFO);
	drain::getLog().USE_VT100 = true;
	Logger mout(__FILE__, __FUNCTION__);


	// drain::getLog().setVerbosity(LOG_INFO);

	if (argc == 2){
		if (strcmp(argv[1], "test") == 0){
			run_tests();
		}
		return 0;
	}
	else if (argc < 4){
		std::cerr << "Usage:\n  " << argv[0] << " <keychars> <sample-string>  <key>=<value> <key2>=<value2> ...\n";
		std::cerr << "Example:\n  " << argv[0] << " '[a-zA-Z0-9]+'  'Hello, ${e} and ${pi}! My name is ${x}.'  e=world  x=test\n";
		std::cerr << "Example:\n  " << argv[0] << " '\\w+' 'Hello, ${e} and ${pi}! My name is ${x}.'  e=world  x=test\n";
		std::cerr << "Example:\n  " << argv[0] << " '[a-zA-Z0-9][a-zA-Z0-9_:]*' 'Hello ${unknown} Neper-${x}, ${e} ${y|%4.3f} ${e|%06.2f} ${e|:6:2}..'  x=test y=2.7182818284590452354\n";
		// mapper.setValidChars("[a-zA-Z0-9][a-zA-Z0-9_:]*");
		// std::cerr << "Running tests...\n";

		return 1;
	}


	/// Initialize StringMapper to accept variable names containing letters of argv[1].
	StringMapper mapper; //(argv[1]);

	mapper.setValidChars(argv[1]);

	mout.special(mapper);

	/// Parse string argv[2] containing variables like "${key}".
	mout.info("Parse string argv[2] containing variables like '${key}'.");

	mapper.parse(argv[2], true);

	mout.warn("Initial parsed state: ", mapper);

	/// Assign variables to the map
	typedef std::map<std::string,std::string> map_t;
	//typedef std::map<std::string,float> m2;
	map_t m;
	m["sqrt2"]  = "1.41421356237309504880";
	m["exp"]    = "2.7182818284590452354";

	/// Assign optional further values
	for (int i = 3; i < argc; ++i) {
		const std::string a = argv[i];
		mout.info("Handling user defined assignment: ", a);
		std::size_t j = a.find('=');
		if (j != std::string::npos){
			m[a.substr(0,j)] = a.substr(j+1);
		}
		else {
			mout.error("arg[", i, "]=", a, " not an assignment: <key>=<value>\n");
		}

	}

	mout.info("Debugging after assignments:\n");
	mapper.debug(std::cerr, m);
	std::cout << '\n';

	std::cout << "Alternative 1: format a map using StringMapper (and an optional formatter):\n";
	drain::VariableFormatter<map_t::mapped_type> formatter;

	std::cout << "-1 = keep:  ";
	mapper.toStream(std::cout, m, StringMapper::KEEP_MISSING_VARIABLE, formatter);
	std::cout << '\n';
	std::cout << " 0 = clear: ";
	mapper.toStream(std::cout, m, StringMapper::REMOVE_MISSING_VARIABLE, formatter);
	std::cout << '\n';
	std::cout << ">0 = char:  ";
	mapper.toStream(std::cout, m, 'X', formatter);
	std::cout << '\n';
	std::cout << '\n';


	std::cout << "Alternative 2: expanding variables inside the StringMapper, ie. turning its variables to constants.\n";

	std::cout << "Original string:\n  ";
	std::cout << mapper << std::endl;

	std::cout << "After expansion by given variables:\n  ";
	mapper.expand(m);
	std::cout << mapper << std::endl;

	std::cout << "After further expansion by another map (float valued, pi=3.14..., e=2.73...):\n  ";
	std::map<std::string,float> m2;
	m2["pi"] = M_PI;
	m2["e"]  = M_E;
	mapper.expand(m2);
	std::cout << mapper << std::endl;

	return 0;
}
