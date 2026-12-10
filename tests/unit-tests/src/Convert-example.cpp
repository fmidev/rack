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
  REQUIRE: drain/{Castable,Caster,FlexibleVariable,Log,Reference,RegExp,Sprinter,StringTools,TextStyleVT100,TypeUtils,Variable,VariableBase}.cpp
  g+ + -I. drain/examples/Time-example.cpp drain/util/Time.cpp -o Time-example
 */

#include <stdlib.h>
#include <iostream>
#include <cassert>
#include <type_traits>

#include <drain/Log.h>
#include <drain/Convert.h>
// 
#include <drain/Variable.h>
// #include <drain/FlexibleVariable.h>
#include <drain/Reference.h>
#include <drain/util/Test.h>
#include <cstring>

namespace drain {

/// drain::Variable source: uses its built-in cast operator.
/*
template <>
struct Converter<Variable> {
	template <class U>
	static void to(const Variable & src, U & dst){
		dst = (const U) src;
	}
};
*/
}






template <class T1, class T2>
void check(const T1 & src, const T2 & truth){

	drain::Logger mout(__FILE__, __FUNCTION__);
	T2 dst;
	drain::Convert::convert(src, dst);
	mout.note("Compare: ", src, " [", drain::TypeName<T1>::str(), "] ==> ", dst, " [", drain::TypeName<T2>::str(), "] ?= ", truth);
	if (dst == truth){
		mout.success<LOG_NOTICE>("OK");
	}
	else {
		mout.note("  >", dst);
		mout.note("  <", truth);
		mout.error("Test failed [", drain::TypeName<T2>::str(), "]");
	}

}

template <class T1>
inline
void check(const T1 & src, const char *truth){
	check(src, std::string(truth));
}



/// Converts the source to the type of the reference value and compares them (as a test).
template <class T1, class T2>
void expectConversion(const std::string & title, const T1 & src, const T2 & truth){
	T2 dst;
	drain::Convert::convert(src, dst);
	DRAIN_TEST(title, expectEqual, dst, truth);
}

template <class T1>
inline
void expectConversion(const std::string & title, const T1 & src, const char *truth){
	expectConversion(title, src, std::string(truth));
}

void run_tests(){

	double d = 1.23456;
	int    i = 32768;
	std::string s = "Hello, world!";
	const char cs[6] = "Test!";

	expectConversion("double to double", d, d);
	expectConversion("int to int", i, i);
	expectConversion("string to string", s, s);
	expectConversion("char array literal to string", "Hello, world!", "Hello, world!");

	expectConversion("double to double (literal)", d, 1.23456);
	expectConversion("double to string", d, "1.23456");
	expectConversion("string to double", "1.23456", d);

	expectConversion("int to string", i, "32768");
	expectConversion("int to long", i, long(i));

	expectConversion("char array to char array source", cs, "Test!");

	expectConversion("bool true to string", true, "true");
	expectConversion("bool false to string", false, "false");
	expectConversion("string to bool true", "true", true);
	expectConversion("string to bool false", "false", false);

	expectConversion("bool true to int", true, 1);
	expectConversion("bool false to int", false, 0);
	expectConversion("int 0 to bool", 0, false);
	expectConversion("int 1 to bool", 1, true);
	expectConversion("double -12.345 to bool", -12.345, true);

	drain::Variable v = 12345;
	expectConversion("Variable to int", v, 12345);
	expectConversion("Variable to string", v, "12345");
	expectConversion("Variable to double", v, 12345.0);
	expectConversion("Variable string to int", v.toStr(), 12345);

	drain::Reference r(d);
	expectConversion("Reference to double", r, d);
	expectConversion("Reference string to double", r.toStr(), d);
}

/// Demonstrates usage of drain::Convert class.
/**

 \code
   ./Time-example '2018/11/16 22:58 0' '%Y/%m/%d %H:%M %s' '%d.%m.%Y %H:%M,%S %Z'
   \endcode
*/
int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	drain::getLog().setVerbosity(10);
	drain::Logger mout(__FILE__, __FUNCTION__);


	double d = 1.23456;
	int    i = 32768;
	std::string s = "Hello, world!";
	const char cs[6] = "Test!";

	check(d, d);
	check(i, i);
	check(s, s);

	check("Hello, world!", "Hello, world!");

	check(d,  1.23456);
	check(d, "1.23456");
	check("1.23456", d);

	check(i,  "32768");
	check(i, long(i));

	check(cs, cs);
	check(cs, "Test!");


	check(true, "true");
	check(false, "false");
	check("true", true);
	check("false", false);
	
	check(true,  1);
	check(false, 0);
	check(0, false);
	check(1, true);
	check(-12.345, true);
	
	drain::Variable v = 12345;
	check(v, 12345);
	check(v, "12345");
	check(v, 12345.0);
	check(v.toStr(), 12345);


	drain::Reference r(d);
	check(r, d);
	check(r.toStr(), d);

	if (argc <= 1){
		std::cout << "Test program (under construction).\n";
		std::cout << "Usage:\n  "   << argv[0] << " args...\n";
		return 0;
	}


	for (int a = 1; a < argc; ++a) {

		// under construction
		// const char *arg = argv[a];
		// mout.special("Variable");

	}


	return 0;
}
