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

  REQUIRE: drain/{Log,Sprinter,TextStyleVT100}.cpp
  REQUIRE: drain/util/FlagBase.cpp

  pikamake.sh drain/examples/Sprinter-example.cpp

  g+ + -I. drain/examples/Sprinter-example.cpp drain/util/Sprinter.cpp -o Sprinter-example
 */
#include <cstring>
#include <list>
#include <map>
#include <sstream>
#include <vector>

#include <drain/Log.h>
#include <drain/Sprinter.h>
#include <drain/util/Test.h>
//#include <drain/util/EnumUtils.h>


/// Prints the object using the given layout and compares the result to the required string.
template <class T>
void test(const std::string & description, const drain::SprinterLayout & layout, const T & object, const std::string & require){
	const std::string s = drain::sprinter(object, layout).str();
	DRAIN_TEST(description, expectEqual, s, require);
}

/// Demonstrates usage of drain::Sprinter<>
/**

 Oddities with time zone. Looks like it is GMT initially, but changes to local(e) (e.g. EET)
 if unix seconds are given (%s):

 \code
     \endcode
*/
void run_tests(){

	// JSON element tests
	const drain::SprinterLayout & jl = drain::Sprinter::jsonLayout;
	test("Scalar (int)", jl, 1, "1");
	test("Scalar (double)", jl, 1.2345, "1.2345");
	test("Scalar (char)", jl, 'q', "\"q\"");
	test("Boolean true", jl, true, "true");
	test("Boolean false", jl, false, "false");
	test("Null ptr", jl, (double *)0, "null");
	test("Vector (int)", jl, std::vector<int>({12,345,678}), "[12,345,678]");
	test("Vector (double)", jl, std::vector<double>({1,2.1,3.3}), "[1,2.1,3.3]");
	test("Vector (char)", jl, std::vector<char>({'a','b','c'}), "[\"a\",\"b\",\"c\"]");
	test("Vector (bool)", jl, std::vector<bool>({true,false,true}), "[true,false,true]");
	test("String", jl, "Hello, world!", "\"Hello, world!\"");
	test("Map", jl, std::map<std::string, unsigned short>({{"x",1}, {"K", 1024}, {"abc", 123}}), "{\"K\":1024,\"abc\":123,\"x\":1}");

	// Default layout
	DRAIN_TEST("default: int", expectEqual, drain::sprinter(12345).str(), "12345");
	DRAIN_TEST("default: char", expectEqual, drain::sprinter('X').str(), "\"X\"");
	DRAIN_TEST("default: string", expectEqual, drain::sprinter("Reijo").str(), "\"Reijo\"");
	{
		std::pair<std::string, unsigned short> entry("KOE", 27);
		DRAIN_TEST("default: pair", expectEqual, drain::sprinter(entry).str(), "\"KOE\":27");
	}
	DRAIN_TEST("default: vector", expectEqual, drain::sprinter(std::vector<float>({0.1, 0.3, 0.4})).str(), "[0.1,0.3,0.4]");
	DRAIN_TEST("default: list", expectEqual, drain::sprinter(std::list<short>({1,3,5,7})).str(), "[1,3,5,7]");

	// Layouts
	const std::map<std::string, unsigned short> m = {{"A",1}, {"b", 23}, {"c", 456}};
	DRAIN_TEST("default: map", expectEqual, drain::sprinter(m).str(), "{\"A\":1,\"b\":23,\"c\":456}");
	// The fourth argument of sprinter(m, "|,|", "{,}", "<:>", "''") is for string values, not for keys, so it does not show here:
	// the values of m are numbers. Keys have a layout of their own, the fifth argument.
	DRAIN_TEST("custom chars: map", expectEqual, drain::sprinter(m, "|,|", "{,}", "<:>", "''").str(), "{<A:1>,<b:23>,<c:456>}");
	DRAIN_TEST("custom chars: map, quoted keys", expectEqual, drain::sprinter(m, "|,|", "{,}", "<:>", "''", "\"\"").str(), "{<\"A\":1>,<\"b\":23>,<\"c\":456>}");
	{
		const std::map<std::string, std::string> ms = {{"A","x"}, {"b","y"}};
		DRAIN_TEST("custom chars: map of strings, quoted values", expectEqual, drain::sprinter(ms, "|,|", "{,}", "<:>", "''").str(), "{<A:'x'>,<b:'y'>}");
		DRAIN_TEST("custom chars: map of strings, quoted keys and values", expectEqual, drain::sprinter(ms, "|,|", "{,}", "<:>", "''", "``").str(), "{<`A`:'x'>,<`b`:'y'>}");
	}
	test("emptyLayout: map", drain::Sprinter::emptyLayout, m, "A1b23c456");
	test("plainLayout: map", drain::Sprinter::plainLayout, m, "A,1,b,23,c,456");
	test("defaultLayout: map", drain::Sprinter::defaultLayout, m, "{(A,1),(b,23),(c,456)}");
	test("lineLayout: map", drain::Sprinter::lineLayout, m, "A=1\nb=23\nc=456");
	test("jsonLayout: map", drain::Sprinter::jsonLayout, m, "{\"A\":1,\"b\":23,\"c\":456}");
	test("cppLayout: map", drain::Sprinter::cppLayout, m, "{{\"A\",1},{\"b\",23},{\"c\",456}}");

	// User-defined layout class
	class DotLayout : public drain::SprinterLayout {
	public:
		DotLayout() : SprinterLayout("*","[ ]", "=", "\"\""){};
	};
	typedef std::map<std::string,double> map_t;
	const map_t m2 = {{"koe", 123.45}};
	typedef drain::Sprintlet<map_t, DotLayout> AttrSprintlet;
	std::stringstream sstr;
	sstr << AttrSprintlet(m2);
	DRAIN_TEST("Sprintlet: user-defined layout", expectEqual, sstr.str(), "[koe=123.45]");
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	drain::getLog().setVerbosity(LOG_INFO);
	//drain::getLog().setVerbosity(LOG_DEBUG);
	drain::Logger mout(__FILE__, __FUNCTION__);


	mout.attention("JSON element tests");
	//std::cout << drain::sprinter(null) << '\n';

	const drain::SprinterLayout & jl = drain::Sprinter::jsonLayout;
	test("Scalar (int)   ", jl, 1, "1");
	test("Scalar (double)", jl, 1.2345, "1.2345");
	test("Scalar (char)  ", jl, 'q', "\"q\"");
	test("Boolean        ", jl, true, "true");
	test("Boolean        ", jl, false, "false");
	test("Null ptr       ", jl, (double *)0, "null");
	test("Vector (int)   ", jl, std::vector<int>({12,345,678}), "[12,345,678]");
	test("Vector (double)", jl, std::vector<double>({1,2.1,3.3}), "[1,2.1,3.3]");
	test("Vector (char)  ", jl, std::vector<char>({'a','b','c'}), "[\"a\",\"b\",\"c\"]");
	test("Vector (bool)", jl, std::vector<bool>({true,false,true}), "[true,false,true]");
	test("String", jl, "Hello, world!", "\"Hello, world!\"");

	test("Map", jl,std::map<std::string, unsigned short>({{"x",1}, {"K", 1024}, {"abc", 123}}), "{\"K\":1024,\"abc\":123,\"x\":1}");

	//test("Scalar (double)", drain::Sprinter::jsonLayout, 1.2345, "1.2345");

	/*
	enum E1 {A, B ,C};
	enum E2 {K, L, M, N};

	const std::type_info & e1 = typeid(E1);
	const std::type_info & e2 = typeid(E2);

	std::cout << e1.name() << ' ' << sizeof(E1) << '\n';
	std::cout << e2.name() << ' ' << sizeof(E2) << '\n';

	E1 v1 = C;
	E2 v2 = M;
	std::cout << (C==2) << '?' << (C==127) << '\n';
	*/

	//drain::image::PaletteEntry entry;

	// entry.set({1.0,0,1.0});


	/// Set output formatting.
	/// std::string formatOut("%d.%m.%Y %H:%M,%S");
	//std::cout << drain::sprinter("Enum >", E1::C, "<") << '\n';

	std::cout << drain::sprinter(12345) << '\n';
	std::cout << drain::sprinter('X') << '\n';
	std::cout << drain::sprinter("Reijo") << '\n';
	std::string s("String");
	std::cout << drain::sprinter(&s) << '\n';
	const char *s2 = "String2";
	std::cout << s2 << '\n';


	//typedef std::pair<std::string, unsigned short> entry_t;
	std::pair<std::string, unsigned short> entry("KOE", 27);
	std::cout << drain::sprinter(entry) << '\n';

	std::vector<float> vect = {0.1, 0.3, 0.4};
	std::cout << drain::sprinter(vect) << '\n';

	std::list<short> shortlist = {1,3,5,7};
	std::cout << drain::sprinter(shortlist) << '\n';

	std::map<std::string, unsigned short> m = {{"A",1}, {"b", 23}, {"c", 456}};
	std::cout << drain::sprinter(m) << '\n';
	std::cout << drain::sprinter(m,"|,|", "{,}", "<:>", "''") << '\n';
	// std::cout << drain::sprinter(m,"-=", "[]") << '\n';
	std::cout << "standard\n";
	std::cout << drain::sprinter(m, drain::Sprinter::emptyLayout) << '\n';
	std::cout << drain::sprinter(m, drain::Sprinter::plainLayout) << '\n';
	std::cout << drain::sprinter(m, drain::Sprinter::defaultLayout) << '\n';
	std::cout << drain::sprinter(m, drain::Sprinter::lineLayout) << '\n';
	std::cout << drain::sprinter(m, drain::Sprinter::jsonLayout) << '\n';
	std::cout << drain::sprinter(m, drain::Sprinter::cppLayout) << '\n';


	// https://www.w3.org/TR/xml-entity-names/025.html

	drain::SprinterLayout dotAttributeLayout("*","[ ]", "=", "\"\"");

	class DotLayout : public drain::SprinterLayout {

	public:

		inline
		DotLayout() : SprinterLayout("*","[ ]", "=", "\"\""){};

		// inline
		// DotLayout(const DotLayout & layout) : SprinterLayout("*","[ ]", "=", "\"\""){};

	};

	// drain::VariableMap
	typedef std::map<std::string,double> map_t;
	map_t m2 = {{"koe", 123.45}};

	typedef drain::Sprintlet<map_t, DotLayout> AttrSprintlet;

	std::cout << AttrSprintlet(m2) << '\n';

	return 0;
}
