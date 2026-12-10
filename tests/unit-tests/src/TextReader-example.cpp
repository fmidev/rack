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
REQUIRE:    drain/util/{Log,TextReader,TextStyleVT100}.cpp
pikamake.sh drain/examples/TextReader-example.cpp

 */

#include <list>
#include <sstream>

#include <cstring>
#include <drain/Log.h>
#include <drain/util/TextReader.h>
#include <drain/util/Test.h>

class CppValueReader : public drain::TextReader {

public:

	/// Default. For scalars etc.
	template <class T>
	static
	char scan(std::istream & istr, T & dst){
		return scanSegmentToValue(istr, ",}", dst);
	}

	template <class T>
	static
	char scan(std::istream & istr, std::list<T> & dst);

	template <class T1,class T2>
	static
	char scan(std::istream & istr, std::pair<T1,T2> & dst);


};

template <class T1,class T2>
char CppValueReader::scan(std::istream & istr, std::pair<T1,T2> & dst){
	//return scanSegmentToValue(istr, ",}", dst);
	char c;
	c = scan(istr, dst.first);
	if (c != ','){
		throw std::runtime_error("illegal char, expected comma ");
	}
	// REVISED: scanSegment() leaves the end char in the stream, so the comma must be skipped here.
	// Earlier, the second scan saw the comma at once: the second value was never read and ',' was returned.
	istr.get();
	c = scan(istr, dst.second);
	return c; // can be ',' or '}'
}

template <>
char CppValueReader::scan(std::istream & istr, std::string & dst){
	char c = scanSegmentToValue(istr, "\"", dst);
	std::cout << " end char " << c << '\n';
	return c;
}


void test2(const std::string & s){
	std::stringstream sstr(s);
	std::cout << sstr.str() << '\n';
	std::string s2;
	CppValueReader::scan(sstr, s2);
	std::cout << s << " <- " << sstr.str() << " <- " << s2 << '\n';
}

void run_tests(){

	{
		std::stringstream sstr("abc,def}ghi");
		std::string s = drain::TextReader::scanSegment(sstr, ",}");
		DRAIN_TEST("scanSegment: segment", expectEqual, s, "abc");
		// The documentation says the end char is "passed in input stream", i.e. it is left there (peek) -- or is it consumed?
		DRAIN_TEST("scanSegment: next char in stream", expectEqual, (char)sstr.peek(), ',');
		sstr.get(); // the end char must be skipped by the caller
		std::stringstream out;
		char c = drain::TextReader::scanSegment(sstr, ",}", out);
		DRAIN_TEST("scanSegment (ostream): segment", expectEqual, out.str(), "def");
		DRAIN_TEST("scanSegment (ostream): end char returned", expectEqual, c, '}');
		c = drain::TextReader::scanSegment(sstr, ",}", out);
		sstr.get();
		c = drain::TextReader::scanSegment(sstr, ",}", out);
		// NOTE: at end-of-file the previous char is returned (documented: null char)
		DRAIN_TEST("scanSegment: end of file returns the previous char", expectEqual, c, 'i');
		DRAIN_TEST("scanSegment: rest read", expectEqual, out.str(), "defghi");
		{
			std::stringstream escaped("a\\,b\\\"c,d");
			DRAIN_TEST("scanSegment: escaped chars", expectEqual, drain::TextReader::scanSegment(escaped, ","), "a,b\"c");
		}
	}

	{
		std::stringstream sstr("12,3.5,hello}");
		int i = 0;
		double d = 0.0;
		std::string s;
		char c = drain::TextReader::scanSegmentToValue(sstr, ",}", i);
		DRAIN_TEST("scanSegmentToValue: int", expectEqual, i, 12);
		DRAIN_TEST("scanSegmentToValue: int end char", expectEqual, c, ',');
		sstr.get();
		c = drain::TextReader::scanSegmentToValue(sstr, ",}", d);
		DRAIN_TEST("scanSegmentToValue: double", expectEqual, d, 3.5);
		sstr.get();
		c = drain::TextReader::scanSegmentToValue(sstr, ",}", s);
		DRAIN_TEST("scanSegmentToValue: string", expectEqual, s, "hello");
		DRAIN_TEST("scanSegmentToValue: string end char", expectEqual, c, '}');
	}

	{
		std::stringstream sstr("  \t\n  x y");
		char c = drain::TextReader::skipWhiteSpace(sstr);
		// NOTE: documented to return the last skipped char, but always returns the null char: the
		// statement "return c" is commented out in skipChars(), and at end-of-file the loop also ends with peek()==EOF
		DRAIN_TEST("skipWhiteSpace: return value", expectEqual, (int)c, 0);
		DRAIN_TEST("skipWhiteSpace: stops at non-white", expectEqual, (char)sstr.peek(), 'x');
		std::stringstream sstr2("xyz");
		DRAIN_TEST("skipWhiteSpace: nothing to skip gives null", expectEqual, (int)drain::TextReader::skipWhiteSpace(sstr2), 0);
		std::stringstream onlyWhite("  \n");
		DRAIN_TEST("skipWhiteSpace: until end-of-file, return value", expectEqual, (int)drain::TextReader::skipWhiteSpace(onlyWhite), 0);
		std::stringstream sstr3("--=a");
		drain::TextReader::skipChars(sstr3, "-=");
		DRAIN_TEST("skipChars: custom chars", expectEqual, (char)sstr3.peek(), 'a');
	}

	// A derived reader: values of a pair
	{
		// The end char of a segment is left in the stream; the pair reader skips the comma itself
		std::stringstream sstr("5,2.5}");
		std::pair<int,double> p(0, -1.0);
		char c = CppValueReader::scan(sstr, p);
		DRAIN_TEST("pair: first", expectEqual, p.first, 5);
		DRAIN_TEST("pair: second", expectEqual, p.second, 2.5);
		DRAIN_TEST("pair: end char", expectEqual, c, '}');
	}
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	drain::TextReader test;
	//test.debug(std::cout);

	test2("{koe}\", test");

	if (argc < 0){
		std::cerr << "Assign variables and literals quickly to a string(stream) \n";
		std::cerr << "Usage:\n\t" << argv[0] << " arg [ args...] <x>,<x2>,...\n";
		std::cerr << "Example:\n\t " << argv[0] << " world and the rest of the world\n";
		return 1;
	}



	//std::cout << "Moi" << '\n';

	// std::cout << test << '\n';

	for (int i=1; i<argc; ++i){
		// test.reset();
		// test.set(argv[i]);
		// std::cout << "now " << test << '\n';
	}
	//std::cerr << drain::StringBuilder("Hello '", argv[1], "', and the rest ", argc-2 , " arguments...")       << std::endl;


	return 0;
}
