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

	// More formatting, including numeric formats applied on a string valued variable
	test_format(fmt, "Substring, pos and count", std::string("abcdef"), ":0:2", "ab");
	test_format(fmt, "Substring until end",      std::string("abcdef"), ":2",   "cdef");
	test_format(fmt, "Float, 2 decimals",        std::string("3.14159"), "%.2f", "3.14");
	test_format(fmt, "Float, exponent",          std::string("3.14159"), "%e", "3.141590e+00");
	test_format(fmt, "Hexadecimal",              std::string("255"), "%x", "ff");
	test_format(fmt, "String, right aligned",    std::string("abc"), "%6s",  "   abc");
	test_format(fmt, "String, left aligned",     std::string("abc"), "%-6s", "abc   ");

	// Parsing: literals and variables
	{
		StringMapper p;
		p.parse("");
		DRAIN_TEST("Parse empty: no segments", expectEqual, p.size(), 0);
		DRAIN_TEST("Parse empty: literal", expectTrue, p.isLiteral());

		p.parse("Hello");
		DRAIN_TEST("Parse literal: one segment", expectEqual, p.size(), 1);
		DRAIN_TEST("Parse literal: literal", expectTrue, p.isLiteral());
		DRAIN_TEST("Parse literal: not a variable", expectFalse, p.front().isVariable());

		p.parse("Hello, ${e}!");
		DRAIN_TEST("Parse mixed: three segments", expectEqual, p.size(), 3);
		DRAIN_TEST("Parse mixed: not literal", expectFalse, p.isLiteral());
		StringMapper::const_iterator it = p.begin();
		DRAIN_TEST("Parse mixed: [0] is literal", expectFalse, it->isVariable());
		DRAIN_CHECK(expectEqual, it->getStr(), "Hello, ");
		++it;
		DRAIN_TEST("Parse mixed: [1] is variable", expectTrue, it->isVariable());
		DRAIN_CHECK(expectEqual, it->getStr(), "e");
		DRAIN_CHECK(expectEqual, it->getFormat(), "");
		++it;
		DRAIN_CHECK(expectEqual, it->getStr(), "!");

		p.parse("${a}${b}");
		DRAIN_TEST("Parse adjacent variables", expectEqual, p.size(), 2);

		// Parsing again replaces the earlier content
		p.parse("x");
		DRAIN_TEST("Parse again: old content cleared", expectEqual, p.size(), 1);

		StringMapper constructed("Hello ${x}");
		DRAIN_TEST("Constructor parses format", expectEqual, constructed.size(), 2);
	}

	// Parsing: variable formats
	{
		StringMapper p;
		p.parse("${x|%4.2f}");
		DRAIN_TEST("Format: variable", expectTrue, p.front().isVariable());
		DRAIN_CHECK(expectEqual, p.front().getStr(), "x");
		DRAIN_CHECK(expectEqual, p.front().getFormat(), "%4.2f");

		p.parse("${x|}");
		DRAIN_TEST("Empty format: still a variable", expectTrue, p.front().isVariable());
		DRAIN_CHECK(expectEqual, p.front().getFormat(), "");

		p.enableFormatting(false);
		p.parse("${x|%4.2f}");
		DRAIN_TEST("Formatting disabled: taken as literal", expectTrue, p.isLiteral());
		DRAIN_CHECK(expectEqual, p.front().getStr(), "${x|%4.2f}");
	}

	// Parsing: valid characters of variable names
	{
		StringMapper p;
		p.parse("${a-b}");
		DRAIN_TEST("Default valid chars: hyphen rejected", expectTrue, p.isLiteral());

		p.setValidChars("[a-z-]+");
		p.parse("${a-b}");
		DRAIN_TEST("Custom valid chars: hyphen accepted", expectFalse, p.isLiteral());
		DRAIN_CHECK(expectEqual, p.front().getStr(), "a-b");
	}

	// Parsing: escaped characters
	{
		StringMapper p;
		p.parse("a\\tb", false);
		DRAIN_CHECK(expectEqual, p.front().getStr(), "a\\tb");
		p.parse("a\\tb", true);
		DRAIN_CHECK(expectEqual, p.front().getStr(), "a\tb");
	}

	// Output of the parsed mapper: variables are shown as ${name} or ${name|format}, so that it can be parsed again
	{
		StringMapper p;
		p.parse("Hello, ${e} and ${pi|%.2f}!");
		std::stringstream sstr;
		sstr << p;
		DRAIN_CHECK(expectEqual, sstr.str(), "Hello, ${e} and ${pi|%.2f}!");

		StringMapper again;
		again.parse(sstr.str());
		std::stringstream sstr2;
		sstr2 << again;
		DRAIN_TEST("Output parses to the same", expectEqual, sstr2.str(), sstr.str());
	}

	// Shell shorthand $name (without braces) is not a variable
	{
		StringMapper p;
		p.parse("$x and ${y}");
		DRAIN_TEST("Dollar without braces: two segments", expectEqual, p.size(), 2);
		DRAIN_CHECK(expectEqual, p.front().getStr(), "$x and ");
		DRAIN_TEST("Dollar without braces: literal", expectFalse, p.front().isVariable());
	}

	// Expansion of variables: missing variables
	{
		StringMapper p;
		p.parse("[${a}|${b}]");
		str_map v;
		v["a"] = "1";
		DRAIN_CHECK(expectEqual, p.toStr(v, StringMapper::KEEP_MISSING_VARIABLE),   "[1|${b}]");
		DRAIN_CHECK(expectEqual, p.toStr(v, StringMapper::REMOVE_MISSING_VARIABLE), "[1|]");
		DRAIN_CHECK(expectEqual, p.toStr(v, 'X'), "[1|X]");

		// A kept variable retains its format, so that it can be expanded later
		StringMapper q;
		q.parse("${a|%03d} ${b|%.1f}");
		const std::string kept = q.toStr(v, StringMapper::KEEP_MISSING_VARIABLE);
		DRAIN_TEST("Keep missing: format retained", expectEqual, kept, "001 ${b|%.1f}");

		StringMapper later;
		later.parse(kept);
		v["b"] = "2.55";
		DRAIN_TEST("Second pass formats the kept variable", expectEqual, later.toStr(v), "001 2.5");
	}

	// Expansion of variables: numeric values, with and without formatting
	{
		typedef std::map<std::string,double> num_map;
		num_map v;
		v["pi"] = 3.14159265358979;

		StringMapper p;
		p.parse("${pi} ${pi|%.3f} ${pi|%d} ${pi|:0:4}");
		DRAIN_CHECK(expectEqual, p.toStr(v), "3.14159 3.142 3 3.14");
	}

	// Expansion in place: variables become literals, step by step
	{
		StringMapper p;
		p.parse("A=${a}, B=${b}");
		str_map v;

		v["a"] = "1";
		p.expand(v);
		DRAIN_TEST("Expand partially: variables remain", expectFalse, p.isLiteral());
		std::stringstream partial;
		partial << p;
		DRAIN_CHECK(expectEqual, partial.str(), "A=1, B=${b}");

		v["b"] = "2";
		p.expand(v);
		DRAIN_TEST("Expand fully: literal", expectTrue, p.isLiteral());
		std::stringstream full;
		full << p;
		DRAIN_CHECK(expectEqual, full.str(), "A=1, B=2");

		StringMapper q;
		q.parse("A=${a}, B=${zz}");
		q.expand(v, VariableFormatter<std::string>(), StringMapper::REMOVE_MISSING_VARIABLE);
		DRAIN_TEST("Expand removing missing: literal", expectTrue, q.isLiteral());
		std::stringstream removed;
		removed << q;
		DRAIN_CHECK(expectEqual, removed.str(), "A=1, B=");
	}

	// Copying
	{
		StringMapper p;
		p.parse("Hi ${name}!");
		StringMapper c(p);
		DRAIN_TEST("Copy: same segments", expectEqual, c.size(), p.size());
		str_map v;
		v["name"] = "you";
		DRAIN_CHECK(expectEqual, c.toStr(v), "Hi you!");
	}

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
