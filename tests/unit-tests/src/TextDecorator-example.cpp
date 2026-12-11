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
REQUIRE:    drain/{Log,Sprinter,StringTools,TextStyleVT100}.cpp
REQUIRE:    drain/util/{FlagBase,TextDecorator}.cpp

pikamake.sh drain/examples/TextDecorator-example.cpp

 */

//#include <stdlib.h>
//#include <iostream>
#include <sstream>

#include <cstring>
#include <drain/Log.h>
#include <drain/util/TextDecorator.h>
#include <drain/util/Test.h>

template <typename T>
void appendArg(std::stringstream & sstr, const T & arg){

}

void addText(std::stringstream & sstr){
}

template <typename T, typename ... TT>
void addText(std::stringstream & sstr, const T & arg, const TT &... args){
	appendArg(sstr, arg);
	addText(args...);
}




void run_tests(){

	drain::TextDecoratorVt100 d;
	{
		std::stringstream sstr;
		d.begin(sstr);
		DRAIN_TEST("empty decorator: no begin code", expectEqual, sstr.str(), "");
		d.end(sstr);
		DRAIN_TEST("end: reset code", expectEqual, sstr.str(), "\033[0m");
	}
	{
		std::stringstream sstr;
		d.set(drain::TextStyle::GREEN);
		d.begin(sstr);
		DRAIN_TEST("green: code", expectEqual, sstr.str(), "\033[32m");
	}
	{
		std::stringstream sstr;
		d.set(drain::TextStyle::BOLD, drain::TextStyle::GREEN);
		d.begin(sstr);
		DRAIN_TEST("bold+green: codes (style, colour)", expectEqual, sstr.str(), "\033[1;32m");
	}
	{
		std::stringstream sstr;
		d.set("UNDERLINE,GREEN");
		d.begin(sstr);
		DRAIN_TEST("set by string", expectEqual, sstr.str(), "\033[32;4m");
	}
	{
		std::stringstream sstr;
		d.begin(sstr, "CYAN");
		DRAIN_TEST("begin(string): replaces the settings", expectEqual, sstr.str(), "\033[36m");
	}
	{
		// REVISED: the colour is a single value (not bit flags). Earlier, RED gave "30;37;31" (BLACK+GRAY+RED).
		const std::pair<drain::TextStyle::Colour,const char *> colours[] = {
			{drain::TextStyle::BLACK, "30"}, {drain::TextStyle::GRAY, "37"}, {drain::TextStyle::RED, "31"},
			{drain::TextStyle::GREEN, "32"}, {drain::TextStyle::YELLOW, "33"}, {drain::TextStyle::BLUE, "34"},
			{drain::TextStyle::PURPLE, "35"}, {drain::TextStyle::CYAN, "36"}, {drain::TextStyle::WHITE, "97"}};
		for (const auto & c: colours){
			std::stringstream sstr;
			d.set(c.first);
			d.begin(sstr);
			DRAIN_TEST(std::string("single colour code ") + c.second, expectEqual, sstr.str(), std::string("\033[") + c.second + "m");
		}
	}
	{
		d.reset();
		std::stringstream sstr;
		d.begin(sstr);
		DRAIN_TEST("reset: no code", expectEqual, sstr.str(), "");
	}
	{
		d.reset();
		d.add(drain::TextStyle::ITALIC);
		d.add(drain::TextStyle::GREEN);
		std::stringstream sstr;
		d.begin(sstr);
		DRAIN_TEST("add: accumulates", expectEqual, sstr.str(), "\033[3;32m");
	}
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	drain::TextStyleVT100 vt100; //(drain::TextStyle::BLUE, drain::TextStyle::UNDERLINE);

	//drain::TextStyleVT100();
	std::cout << vt100 << " kokkeilu "; // << drain::TextStyleVT100();  // drain::TextStyle::RESET
	//operator<<(std::cout, vt100); // BUG! Solves to operator<<(std::cout, Type!);

	vt100.set(drain::TextStyle::BLUE, drain::TextStyle::UNDERLINE);


	//exit(0);

	std::stringstream sstr;
	vt100.write(sstr, drain::TextStyle::BLUE, "Kokeilu", " jatkuu..", drain::TextStyle::RED, "...valkoisena",
			drain::TextStyle::BOLD, " kuuna ",
			drain::TextStyle::UNDERLINE, drain::TextStyle::DIM, "haaleana", drain::TextStyle::REVERSE, " reverssinä ",
			drain::TextStyle::BOLD, " polttosena ", drain::TextStyle::GREEN);

	std::cout << sstr.str() << std::endl;






	if (argc == 1){
		std::cerr << "Assign variables and literals quickly to a string(stream) \n";
		drain::TextDecoratorVt100().debug(std::cerr);

		std::cerr << "Usage:\n\t"    << argv[0] << " <arg> [<args...>]\n";
		std::cerr << "Example:\n\t " << argv[0] << " GRAY  UNDERLINE,RED  BOLD,CYAN\n";
		return 1;
	}

	drain::TextDecoratorVt100 test;
	test.set(drain::TextStyle::UNDERLINE, drain::TextStyle::RED, drain::TextStyle::GREEN, drain::TextStyle::ITALIC);
	//std::cout << "Moi" << '\n';

	std::cout << test << '\n';

	for (int i=1; i<argc; ++i){
		test.reset();
		test.set(argv[i]);
		std::cout << "now " << test << '\n';
		test.begin(std::cout, argv[i]);
		std::cout << " Example text ";
		test.end(std::cout);
		std::cout << '\n';
	}
	//std::cerr << drain::StringBuilder("Hello '", argv[1], "', and the rest ", argc-2 , " arguments...")       << std::endl;


	return 0;
}
