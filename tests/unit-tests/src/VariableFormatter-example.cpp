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
REQUIRE: drain/{Caster,Castable,Log,Reference,Sprinter,StringTools,TextStyleVT100,Variable,VariableBase}.cpp

 */
#include <cmath>
#include <cstring>
#include <iostream>
#include <sstream>
#include <stdexcept>

#include <drain/Log.h>
#include <drain/util/VariableFormatter.h>
#include <drain/util/Test.h>

using namespace drain;

/// Formats a value with a format string and compares the result to the expected string.
template <class T, class T2>
void test_format(const VariableFormatter<T> & formatter, const std::string & desc, const T2 & value, const std::string & fmt, const std::string & truth){
	std::stringstream sstr;
	formatter.formatValue(value, fmt, sstr);
	DRAIN_TEST(desc + " [" + fmt + "]", expectEqual, sstr.str(), truth);
}

/// Checks formatting of values: substrings (":start:length") and printf formats ("%...")
void run_tests(){

	VariableFormatter<std::string> fmt;
	const std::string sqrt2str = "1.41421356237309504880";

	// String values
	test_format(fmt, "Identity mapping (no formatting)", sqrt2str, "", sqrt2str);
	test_format(fmt, "First 5 chars", sqrt2str, ":0:5", "1.414");
	test_format(fmt, "3 chars after first 2 chars", sqrt2str, ":2:3", "414");
	test_format(fmt, "Fill and truncate", sqrt2str, "%05.1f", "001.4");
	test_format(fmt, "Round to integer and fill", sqrt2str, "%04d", "0001");

	// Other string cases
	test_format(fmt, "Rest of the string", sqrt2str, ":18", "4880");
	test_format(fmt, "Zero length", sqrt2str, ":3:0", "");
	test_format(fmt, "Text value", std::string("Hello, world"), ":7:5", "world");
	test_format(fmt, "Text, whole", std::string("Hello"), ":0:5", "Hello");

	// Numeric values
	VariableFormatter<double> dfmt;
	test_format(dfmt, "Double, identity", 2.5, "", "2.5");
	test_format(dfmt, "Double, two decimals", 3.14159, "%.2f", "3.14");
	test_format(dfmt, "Double, width and fill", 2.718, "%08.3f", "0002.718");
	test_format(dfmt, "Double, scientific", 12345.678, "%.2e", "1.23e+04");
	test_format(dfmt, "Double to integer format (truncated)", 7.8, "%d", "7");

	VariableFormatter<int> ifmt;
	test_format(ifmt, "Integer, fill", 42, "%05d", "00042");
	test_format(ifmt, "Integer, hexadecimal", 255, "%x", "ff");
	test_format(ifmt, "Integer to double format", 7, "%.1f", "7.0");
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	if (argc < 3){
		std::cerr << "Formats a value using a format string (\":<start>:<length>\" or printf-style \"%...\")\n";
		std::cerr << "Usage:\n  " << argv[0] << " test\n";
		std::cerr << "Usage:\n  " << argv[0] << " <value> <format>\n";
		std::cerr << "Example:\n  " << argv[0] << " 3.14159265 '%.3f'\n";
		std::cerr << "Example:\n  " << argv[0] << " 3.14159265 ':0:4'\n";
		return 1;
	}

	VariableFormatter<std::string> fmt;
	fmt.formatValue(std::string(argv[1]), argv[2], std::cout);
	std::cout << '\n';

	return 0;
}
