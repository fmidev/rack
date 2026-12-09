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
 R EQUIRE: drain/String.cpp
 REQUIRE: drain/util/{FlagBase,Sprinter}.cpp

 */

#include <stdlib.h>
#include <cstring>
#include <iostream>

#include <drain/Log.h>
#include <drain/Enum.h>
#include <drain/StringBuilder.h>
#include <drain/util/Test.h>

enum E1 {A, B ,C};
enum E2 {K=10, L=11, M=12, N=13};

template <>
const drain::Enum<E2>::dict_t drain::Enum<E2>::dict = {
		DRAIN_ENUM_ENTRY(,K),
		DRAIN_ENUM_ENTRY(,L),
		DRAIN_ENUM_ENTRY(,M),
		DRAIN_ENUM_ENTRY(,N),
};

DRAIN_ENUM_OSTREAM(E2);

//template <class E>
class EnumKey {

public:

	/*
	inline
	EnumKey(const E & value) : key(Enum<E>::dict.getKey(value)){
	};
	*/

	template <class E>
	static inline
	const std::string & get(const E & value){
		return drain::Enum<E>::dict.getKey(value);
	}

};

/*
inline
std::ostream & operator<<(std::ostream &ostr, const E2 & value){
	ostr << drain::Enum<E2>::dict.getKey(value);
	return ostr;
}
*/


/// Checks StringBuilder with different separators and argument types
void run_tests(){

	DRAIN_TEST("separator '|', mixed arguments", expectEqual,
			drain::StringBuilder<'|'>("Koe", A, M, EnumKey::get(K)).str(), "Koe|0|M|K");
	DRAIN_TEST("no separator", expectEqual, drain::StringBuilder<>("a", 1, 'c', 2.5).str(), "a1c2.5");
	DRAIN_TEST("separator ','", expectEqual, drain::StringBuilder<','>("a", 1, 'c').str(), "a,1,c");
	DRAIN_TEST("single string argument", expectEqual, drain::StringBuilder<'|'>("single").str(), "single");
	DRAIN_TEST("empty", expectEqual, drain::StringBuilder<'|'>().str(), "");

	{
		drain::StringBuilder<'-'> sb("x", "y");
		DRAIN_TEST("create: initial", expectEqual, sb.str(), "x-y");
		sb.create("p", "q", "r");
		DRAIN_TEST("create: replaces content", expectEqual, sb.str(), "p-q-r");
		sb.add("s");
		DRAIN_TEST("add: appends with separator", expectEqual, sb.str(), "p-q-r-s");
		sb.add("t", "u");
		DRAIN_TEST("add: several arguments", expectEqual, sb.str(), "p-q-r-s-t-u");
		sb.add();
		DRAIN_TEST("add: nothing", expectEqual, sb.str(), "p-q-r-s-t-u");
		drain::StringBuilder<'-'> empty;
		empty.add("a");
		DRAIN_TEST("add: to empty, no leading separator", expectEqual, empty.str(), "a");
	}

	{
		drain::StringBuilder<'|'> sb("a", "b");
		drain::StringBuilder<'|'> copy(sb);
		DRAIN_TEST("copy", expectEqual, copy.str(), "a|b");
		std::stringstream sstr;
		sstr << sb;
		DRAIN_TEST("ostream", expectEqual, sstr.str(), "a|b");
	}
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	switch (argc) {
	/*
	case 4:
		p2 = argv[3];
		// no break
	case 3:
		p1 = argv[2];
		// no break
	case 2:
		s  = argv[1];
		break;
		*/
	case 1:
			std::cerr << "Replace string within string, or assign to sequences (list, set and vectors)" << std::endl;
			std::cerr << "Usage:\n  "   << argv[0] << " <string> <from> <to>   ..." << std::endl;
			std::cerr << "Usage:\n  "   << argv[0] << " <string> <separator> <trim>   ..." << std::endl;
			std::cerr << "Example:\n  " << argv[0] << " 'Hello, world!' 'world' 'globe'" << std::endl;
			std::cerr << "Example:\n  " << argv[0] << " ' Hello,\t world! ' ',' ' \t\n'" << std::endl;
			break; //return 1;
	default:
			//replaceDemo(argc, argv);
			return 0;
	}


	const std::type_info & e1 = typeid(E1);
	const std::type_info & e2 = typeid(E2);

	std::cout << e1.name() << ' ' << sizeof(E1) << '\n';
	std::cout << e2.name() << ' ' << sizeof(E2) << '\n';

	std::cout << "String: '" << drain::StringBuilder<'|'>("Koe", A, M, EnumKey::get(K))  << "'\n";



	/*
	if (argc == 4){
		std::cout << "Three arguments, running str replace:\n";
		//std::string str(argv[1]);
		std::cout << drain::StringTools::replace(argv[1], argv[2], argv[3]) << '\n';
		return 0;
	}
	*/
	//for (int i = 1; i < argc; ++i) {

	return 0;
}
