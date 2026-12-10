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


int main(int argc, char **argv){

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
