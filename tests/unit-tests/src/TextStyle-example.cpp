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
REs QUIRE:    drain/util/{FlagBase,TextDecorator}.cpp

pikamake.sh drain/examples/TextDecorator-example.cpp

 */

//#include <sstream>
// #include <cassert>
#include <cstring>
#include <sstream>
#include <stdexcept>

#include <drain/Log.h>
#include <drain/TextStyle.h>
#include <drain/TextStyleVT100.h>
#include <drain/util/Test.h>

static
std::string decodeVT100(const std::string & s) {

    std::string result;

    for (unsigned char c : s) {
        if (c == '\033')
            result += "\\033";
        else
            result += c;
    }

    return result;
}

/// Writes the arguments (styles and text) using VT100 codes and compares the result to the expected string.
/**
 *  The control sequences are shown in a readable form, like \033[34m, in the output.
 */
template <class ...TT>
void test_write(const std::string & title, const std::string & expected, const TT & ...args){
	std::stringstream sstr;
	drain::TextStyleVT100 vt100;
	vt100.write(sstr, args...);
	DRAIN_TEST(title, expectEqual, decodeVT100(sstr.str()), decodeVT100(expected));
}


void run_tests(){

	typedef drain::TextStyle TS;

	// Single styles
	test_write("Colour: blue",  "\033[34mblue\033[0m",  TS::BLUE, "blue");
	test_write("Colour: red",   "\033[31mred\033[0m",   TS::RED, "red");
	test_write("Colour: green (scoped)", "\033[32mgreen\033[0m", TS::Colour::GREEN, "green");
	test_write("Colour: black",  "\033[30mblack\033[0m",   TS::BLACK, "black");
	test_write("Colour: yellow", "\033[33myellow\033[0m",  TS::YELLOW, "yellow");
	test_write("Colour: purple", "\033[35mpurple\033[0m",  TS::PURPLE, "purple");
	test_write("Colour: gray",   "\033[37mgray\033[0m",    TS::GRAY, "gray");
	test_write("Colour: white",  "\033[97mwhite\033[0m",   TS::WHITE, "white");
	test_write("Colour: default", "\033[39mdefault\033[0m", TS::DEFAULT_COLOR, "default");
	test_write("Style: bold",    "\033[1mbold\033[0m",     TS::Style::BOLD, "bold");
	test_write("Style: italic",  "\033[3mitalic\033[0m",   TS::Style::ITALIC, "italic");
	test_write("Style: dim",     "\033[2mdim\033[0m",      TS::DIM, "dim");
	test_write("Style: reverse", "\033[7mreverse\033[0m",  TS::REVERSE, "reverse");
	test_write("Line: underline", "\033[4munderline\033[0m", TS::Line::UNDERLINE, "underline");
	// Note: VT100 code 9 is "crossed-out"; overline is 53.
	test_write("Line: overline", "\033[53moverline\033[0m",  TS::Line::OVERLINE, "overline");

	// Several styles combined: codes are joined with ';'
	test_write("Combined: bold, italic", "\033[1;3mbold-italic\033[0m", TS::Style::BOLD, TS::Style::ITALIC, "bold-italic");
	test_write("Combined: colour, style", "\033[31;1mx\033[0m", TS::RED, TS::BOLD, "x");
	test_write("Combined: four styles", "\033[1;3;36;21m bold-italic-double-underline-cyan\033[0m",
			TS::Style::BOLD,
			TS::Style::ITALIC,
			TS::Colour::CYAN,
			TS::Line::DOUBLE_UNDERLINE,
			" bold-italic-double-underline-cyan");

	// Text and styles in turn
	test_write("Sequence: two styled segments", "\033[34ma\033[31mb\033[0m", TS::BLUE, "a", TS::RED, "b");
	test_write("Sequence: leading plain text", "pre \033[1mbold\033[0m", "pre ", TS::BOLD, "bold");
	test_write("Sequence: non-string values", "\033[32m42 3.5\033[0m", TS::GREEN, 42, ' ', 3.5);

	// Control::RESET writes the reset sequence, also in the middle of the arguments
	test_write("RESET: in the middle", "\033[31ma\033[0mb\033[0m", TS::RED, "a", TS::RESET, "b");
	test_write("RESET: last",          "\033[31ma\033[0m\033[0m", TS::RED, "a", TS::RESET);
	test_write("RESET: after plain text", "a\033[0m\033[0m", "a", TS::RESET);
	test_write("RESET: alone",         "\033[0m\033[0m", TS::RESET);

	// Degenerate input: always terminated with the reset code
	test_write("Plain text only", "hello\033[0m", "hello");
	test_write("Nothing", "\033[0m");
	test_write("Style without text", "\033[1m\033[0m", TS::BOLD);

	// Style object collects the settings
	{
		TS style;
		style.set(TS::RED, TS::BOLD, TS::ITALIC, TS::UNDERLINE);
		DRAIN_TEST("TextStyle: colour",    expectEqual, style.colour, TS::RED);
		DRAIN_TEST("TextStyle: line",      expectEqual, style.line, TS::UNDERLINE);
		DRAIN_TEST("TextStyle: two styles", expectEqual, style.style.size(), 2);

		style.add(TS::DIM);
		DRAIN_TEST("TextStyle: add a style", expectEqual, style.style.size(), 3);

		style.add(TS::BOLD);
		DRAIN_TEST("TextStyle: styles are a set", expectEqual, style.style.size(), 3);

		style.set(TS::BLUE);
		DRAIN_TEST("TextStyle: set clears the old styles", expectEqual, style.style.size(), 0);
		DRAIN_TEST("TextStyle: set clears the old line",   expectEqual, style.line, TS::NO_LINE);
		DRAIN_TEST("TextStyle: set assigns colour",        expectEqual, style.colour, TS::BLUE);
	}

	// Control codes in TextStyle::set/add; RESET clears all that has been set
	{
		TS style;
		DRAIN_TEST("TextStyle: initial colour", expectEqual, style.colour, TS::DEFAULT_COLOR);
		DRAIN_TEST("TextStyle: initial line",   expectEqual, style.line, TS::NO_LINE);
		DRAIN_TEST("TextStyle: initial styles", expectEqual, style.style.size(), 0);

		style.set(TS::RED, TS::BOLD);
		style.set(TS::RESET, TS::GREEN);
		DRAIN_TEST("TextStyle: set(RESET, colour): colour", expectEqual, style.colour, TS::GREEN);
		DRAIN_TEST("TextStyle: set(RESET, colour): styles cleared", expectEqual, style.style.size(), 0);

		style.add(TS::BLUE, TS::BOLD, TS::UNDERLINE);
		style.add(TS::RESET, TS::ITALIC);
		DRAIN_TEST("TextStyle: add(RESET, ...) restarts: colour", expectEqual, style.colour, TS::DEFAULT_COLOR);
		DRAIN_TEST("TextStyle: add(RESET, ...) restarts: line", expectEqual, style.line, TS::NO_LINE);
		DRAIN_TEST("TextStyle: add(RESET, ...) restarts: one style", expectEqual, style.style.size(), 1);

		style.set(TS::RED, TS::RESET);
		DRAIN_TEST("TextStyle: RESET in the end", expectEqual, style.colour, TS::DEFAULT_COLOR);
	}

	// Constructor applies its arguments
	{
		drain::TextStyleVT100 empty;
		DRAIN_TEST("VT100 ctor: default colour", expectEqual, empty.colour, TS::DEFAULT_COLOR);
		DRAIN_TEST("VT100 ctor: default styles", expectEqual, empty.style.size(), 0);

		drain::TextStyleVT100 v(TS::RED, TS::BOLD, TS::ITALIC, TS::UNDERLINE);
		DRAIN_TEST("VT100 ctor: colour", expectEqual, v.colour, TS::RED);
		DRAIN_TEST("VT100 ctor: line",   expectEqual, v.line, TS::UNDERLINE);
		DRAIN_TEST("VT100 ctor: styles", expectEqual, v.style.size(), 2);

		drain::TextStyleVT100 r(TS::RED, TS::RESET, TS::BLUE);
		DRAIN_TEST("VT100 ctor: RESET in args", expectEqual, r.colour, TS::BLUE);

		drain::TextStyleVT100 copy(v);
		DRAIN_TEST("VT100 copy ctor: colour", expectEqual, copy.colour, TS::RED);
		DRAIN_TEST("VT100 copy ctor: styles", expectEqual, copy.style.size(), 2);
		drain::TextStyleVT100 & vref = v;
		drain::TextStyleVT100 copy2(vref); // non-const lvalue must still copy
		DRAIN_TEST("VT100 copy ctor (non-const): line", expectEqual, copy2.line, TS::UNDERLINE);
	}

	// Numeric codes
	DRAIN_CHECK(expectEqual, drain::TextStyleVT100::getIntCode(TS::RED), 31);
	DRAIN_CHECK(expectEqual, drain::TextStyleVT100::getIntCode(TS::BOLD), 1);
	DRAIN_CHECK(expectEqual, drain::TextStyleVT100::getIntCode(TS::UNDERLINE), 4);
	{
		bool thrown = false;
		try {
			drain::TextStyleVT100::getIntCode(static_cast<TS::Colour>(99));
		}
		catch (const std::runtime_error & e) {
			thrown = true;
		}
		DRAIN_TEST("Unknown colour code: exception", expectTrue, thrown);
	}

}


int main(int argc, char **argv){

	drain::TextStyleVT100 vt100; //(drain::TextStyle::BLUE, drain::TextStyle::UNDERLINE);

	//vt100.set()

	// std::cout << vt100 << " kokkeilu "; // << drain::TextStyleVT100();  // drain::TextStyle::RESET
	//operator<<(std::cout, vt100); // BUG! Solves to operator<<(std::cout, Type!);

	// vt100.set(drain::TextStyle::BLUE, drain::TextStyle::UNDERLINE);

	if (argc == 1){
		std::cerr << "Assign variables and literals quickly to a string(stream) \n";

		std::cerr << "Usage:\n\t"    << argv[0] << " <arg> [<args...>]\n";
		std::cerr << "Example:\n\t " << argv[0] << " test\n";
		std::cerr << "Example:\n\t " << argv[0] << " GRAY  UNDERLINE,RED  BOLD,CYAN\n";
		return 1;
	}
	else if ((argc == 2) && (strcmp(argv[1],"test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}



	std::stringstream sstr;
	vt100.write(sstr, drain::TextStyle::BLUE, "Kokeilu", " jatkuu..", drain::TextStyle::RED, "...valkoisena",
			drain::TextStyle::BOLD, " kuuna ",
			drain::TextStyle::UNDERLINE, drain::TextStyle::DIM, "haaleana", drain::TextStyle::REVERSE, " reverssinä ",
			drain::TextStyle::BOLD, " polttosena ", drain::TextStyle::GREEN);

	std::cout << sstr.str() << std::endl;



	/*
	for (int i=1; i<argc; ++i){
		test.reset();
		test.set(argv[i]);
		std::cout << "now " << test << '\n';
		test.begin(std::cout, argv[i]);
		std::cout << " Example text ";
		test.end(std::cout);
		std::cout << '\n';
	}
	*/
	//std::cerr << drain::StringBuilder("Hello '", argv[1], "', and the rest ", argc-2 , " arguments...")       << std::endl;


	return 0;
}
