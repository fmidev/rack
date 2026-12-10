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
  REs QUIRE: drain/Type.cpp
  REQUIRE: drain/util/{Log,TextStyleVT100}.cpp
 */

#include <stdlib.h>
#include <iostream>

#include <drain/PseudoTuple.h>
#include <drain/util/Test.h>
#include <cstring>

/*
template <typename T>
const std::string TypeName<T>::name(typeid(T).name());
*/

namespace drain {

/*
template <typename T>
const std::string & TypeName<T>::str(){
	static
	const std::string name(typeid(T).name());
	return name;
}
*/

}  // namespace drain

/// Demonstrates usage of drain::Time class.
/**

 Oddities with time zone. Looks like it is GMT initially, but changes to local(e) (e.g. EET)
 if unix seconds are given (%s):

 \code
   ./Time-example '0 2018/11/16 22:58' '%s %Y/%m/%d %H:%M' '%d.%m.%Y %H:%M,%S %Z'
   ./Time-example '2018/11/16 22:58'   '%Y/%m/%d %H:%M'    '%d.%m.%Y %H:%M,%S %Z'
   ./Time-example '2018/11/16 22:58 0' '%Y/%m/%d %H:%M %s' '%d.%m.%Y %H:%M,%S %Z'
   \endcode
*/





template <class T, typename S, size_t N>
void demo(const drain::PseudoTuple<T,S,N> & tuple){

	typedef drain::PseudoTuple<T,S,N> tuple_t;

	std::cout << "Class:  " << drain::TypeName<tuple_t>::str() << tuple.toStr() << '\n';

	for (typename tuple_t::const_iterator it = tuple.begin(); it != tuple.end(); ++it){
		std::cout << "  item: " << *it << '\n';
	}

	std::cout << '\n';

}

struct Ex1 {
	short int a = 1;
};

struct Ex2 {
	typedef int value_t;
	value_t a = 1;
	value_t b = 2;
};

struct Ex3 {
	char a = 'a';
	char b = 'b';
	char c = 'c';
};


/// Returns true if the function throws an exception.
template <class F>
bool throws(F func){
	try {
		func();
	}
	catch (const std::exception &e) {
		return true;
	}
	return false;
}

void run_tests(){

	typedef drain::PseudoTuple<Ex1,short int> tuple1sint;
	tuple1sint t1int;
	DRAIN_TEST("Ex1: size", expectEqual, t1int.size(), 1);
	DRAIN_TEST("Ex1: value", expectEqual, t1int[0], 1);
	t1int[0] = 7;
	DRAIN_TEST("Ex1: assigned", expectEqual, t1int[0], 7);

	typedef drain::PseudoTuple<Ex2> tuple2int;
	tuple2int t2int;
	DRAIN_TEST("Ex2: size", expectEqual, t2int.size(), 2);
	DRAIN_TEST("Ex2: first", expectEqual, t2int[0], 1);
	DRAIN_TEST("Ex2: second", expectEqual, t2int[1], 2);
	DRAIN_TEST("Ex2: toStr", expectEqual, t2int.toStr(), "1,2");
	t2int[1] = 22;
	DRAIN_TEST("Ex2: member follows", expectEqual, t2int.b, 22);
	int sum = 0;
	for (tuple2int::const_iterator it = t2int.begin(); it != t2int.end(); ++it){
		sum += *it;
	}
	DRAIN_TEST("Ex2: iteration", expectEqual, sum, 23);

	typedef drain::PseudoTuple<Ex3,char> tuple3uchar;
	tuple3uchar t3uchar;
	DRAIN_TEST("Ex3: size", expectEqual, t3uchar.size(), 3);
	DRAIN_TEST("Ex3: last", expectEqual, t3uchar[2], 'c');

	// Struct of a wrong size
	DRAIN_TEST("empty struct with N=1 is rejected", expectTrue, throws([](){
		struct empty {};
		drain::PseudoTuple<empty,int,1> errorTuple;
	}));
	DRAIN_TEST("struct Ex2 with N=4 is rejected", expectTrue, throws([](){
		drain::PseudoTuple<Ex2,int,4> errorTuple;
	}));
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	typedef drain::PseudoTuple<Ex1,short int> tuple1sint;
	tuple1sint t1int;
	demo(t1int);

	typedef drain::PseudoTuple<Ex2> tuple2int;
	tuple2int t2int;
	demo(t2int);

	typedef drain::PseudoTuple<Ex3,char> tuple3uchar;
	tuple3uchar t3uchar;
	demo(t3uchar);

	// Crash tests
	try {
		struct empty {};
		drain::PseudoTuple<empty,int,1> errorTuple;
		demo(errorTuple);
	}
	catch (const std::runtime_error & e){
		std::cerr << e.what() << std::endl;
	}

	// Crash tests
	try {
		struct empty {};
		drain::PseudoTuple<Ex2,int,4> errorTuple;
		demo(errorTuple);
	}
	catch (const std::runtime_error & e){
		std::cerr << e.what() << std::endl;
	}



	/*
	for (tuple2int::iterator it = t2int.begin(); it != t2int.end(); ++it){
		std::cout << "Example:\n  " << *it << '\n';
	}
	*/



	switch (argc){
	case 4:
		// no break
	case 3:
		// no break
	case 2:
		// time.setTime(argv[1], formatIn);
		break;
	default:
		std::cout << "Formats given string. Use quotes if the strings contain spaces.\n";
		std::cout << "Usage:\n  "   << argv[0] << " <time-string> [<format-in>]  [<format-out>]\n";
		std::cout << "Example:\n  " << argv[0] << " " << std::endl;
	}

	// std::cout << time.getTime() << std::endl;
	// std::cout << time.tm_zone << std::endl;
	//  time.str() valid as well.

	return 0;
}
