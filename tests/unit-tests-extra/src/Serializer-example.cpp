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
 *
  REQUIRE: drain/util/{Serializer,PythonSerializer}.cpp
  # drain/StreamBuilder.cpp
  RES-QUIRE: drain/util/{Log,TextStyleVT100,Time}.cpp
 */

#include <stdlib.h>
#include <iostream>
// #include <sstream>
//#include <typeinfo>
#include <map>
#include <list>
#include <vector>
#include <set>
#include <cassert>


#include <drain/util/Serializer.h>
#include <drain/util/PythonSerializer.h>
//#include "Serializer.h"





template <class T>
void test(const drain::Serializer & serializer, const T & value, const std::string & expectedResult){
	std::string s;
	serializer.toStr(s, value);
	//std::cout << value << "\t>" <<  s << "\t?" << expectedResult << std::endl;
	std::cout <<  s << "\t?" << expectedResult << std::endl;
	// assert( s == expectedResult );
}

int main(int argc, char **argv){

	/// Initialize with current time.


	switch (argc){
	case 4:
		// no break
	case 3:
		// no break
	case 2:
		// ime.setTime(argv[1], formatIn);
		break;
	default:
		std::cout << "Formats given string. Use quotes if the strings contain spaces.\n";
		std::cout << "Usage:\n  "   << argv[0] << " <time-string> [<format-in>]  [<format-out>]\n";
		// std::cout << "Example:\n  " << argv[0] << " '" << time.str(formatIn) << "' '" << formatIn << "' '" << formatOut << "'" << std::endl;
	}

	drain::PythonSerializer pyser;

	test(pyser, true, "True");
	test(pyser, false, "False");
	test(pyser, nullptr, "None");
	//test(pyser, NULL, "None");
	test(pyser, 0, "0");
	test(pyser, 123.456, "123.456");
	// todo: format
	// test(pyser, 0.0, "0.00");
	test(pyser, 'a', "'a'");

	test(pyser, "word", "'word'");
	pyser.stringQuote = '"';
	test(pyser, "word", "\"word\"");
	pyser.stringQuote = '\'';
	test(pyser, "word", "'word'");

	std::list<const char *> lc = {"a", "bb", "123.45"};
	test(pyser, lc, "??");

	std::set<std::string> ls = {"a", "bb", "123.45"};
	test(pyser, ls, "??");

	std::pair<char,std::string> lp = {'X', "pair.second"};
	test(pyser, lp, "??");

	std::map<int,std::string> mis = {{67, "files"}, {26, "files"}};
	test(pyser, mis, "??");

	std::map<std::string,std::string> mss = {{"first", "name"}, {"second", "address"}};
	test(pyser, mss, "1?..");
	pyser.stringQuote = '"';
	test(pyser, mss, "2?..");
	return 0;
}
