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
 REQUIRE: drain/{Log,TextStyleVT100}.cpp
 REQUIRE: drain/{Sprinter,StringTools}.cpp

g ++ -I. drain/examples/String-example.cpp drain/util/String.cpp -o String-example
 */

#include <stdlib.h>

#include <typeinfo>
#include <iostream>
#include <sstream>
#include <set>
#include <list>
#include <vector>
#include <map>

#include <cstring>

#include <drain/Log.h>
#include <drain/TextStyle.h>
#include <drain/Type.h>
#include <drain/StringTools.h>
#include <drain/Sprinter.h>
#include <drain/util/Test.h>


/*
template <class T>
void print(const T & container){
	for (typename T::const_iterator it = container.begin(); it!=container.end(); ++it){
		std::cout << "\t'" << *it << "'\n";
	}
}
*/
// template <typename K, typename V>
// void testReplace(std::string & s, const std::map<K,V> & m){
template <typename T>
void testReplace(std::string & s, const T & m){

	std::cout << __FUNCTION__ << ' ';
	//std::cout << drain::TypeName<std::map<K,V> >::str();
	std::cout << drain::TypeName<T>::str();
	// std::cout << "map<" << drain::TypeName<K>::str() << ',' << drain::TypeName<V>::str() << ">";
	std::cout << " = " << drain::sprinter(m, drain::Sprinter::jsonLayout) << ">\n";

	std::cout << "    " << s << '\n';
	// std::string result;
	drain::StringTools::replace(s, m, s);
	std::cout << " -> " << s << '\n';
	std::cout << '\n';

}

/*
void expect(const std::string & result, const std::string & reference){
	if (result == reference){

	}
}
*/
template <typename T>
void compareSequence(const T & result, const T & reference){
	drain::Logger mout(__FUNCTION__);
	if (result == reference){
		mout.accept("OK");
		return;
	}
	else {
		mout.warn("Correct: ", drain::sprinter(reference, drain::Sprinter::jsonLayout));
		mout.warn("Result:  ", drain::sprinter(result,    drain::Sprinter::jsonLayout));
		mout.error("Failed");
	}
}


template <typename T, typename C>
void testSplit(const std::string &s, const T & reference, const C & separatorChars, const std::string & trimChars=""){

	std::cout << __FUNCTION__ << " '" << s << "' with '" << separatorChars << "' => ";
	std::cout << drain::sprinter(reference, drain::Sprinter::jsonLayout) << " # " << drain::TypeName<T>::str() << "\n";

	T result;
	if (trimChars.empty()){
		// Use default trim chars
		drain::StringTools::split(s, result, separatorChars);
	}
	else {
		drain::StringTools::split(s, result, separatorChars, trimChars);
	}
	compareSequence(result, reference);

}


void run_tests(){


	testSplit("a,b,c", std::list<std::string>({"a","b","c"}), ',');
	testSplit("a-b-c", std::list<char>({'a','b','c'}), "-");
	testSplit("1:2:3", std::list<int>({1,2,3}), ':');
	testSplit("1.1/2.22/3.333", std::list<float>({1.1,2.22,3.333}), "/!");
	testSplit("1.1, 2.2222, 3.333333333", std::list<float>({1.1,2.2222,3.333333333}), ",");

	testSplit(" a, b ,c ", std::list<std::string>({"a","b","c"}), ',');

	testSplit(" a, , , d ", std::list<std::string>({"a","", "","d"}), ',');

	testSplit("c,b,a", std::set<char>({'a','b','c'}), ",");

	testSplit("first,", std::list<std::string>({"first",""}), ',');

	// testSplit("fail", std::list<std::string>({"first"}), ',');
	std::string s;


	std::map<char,char> m1 = {
			{'?', '!'},
			{'y', 'Y'},
	};

	s = "How are you today?";
	testReplace(s, m1);
	DRAIN_TEST("replace: map", expectEqual, s, "How are You todaY!");

	std::map<char,std::string> m2 = {
			{'"',  "seconds"},
			{'\'', "minutes"},
			{'d',  "degrees"},
			//{'Å', "Ångströms"},
	};
	s = "Position: (12d,34',56\").";
	testReplace(s, m2);
	DRAIN_TEST("replace: map", expectEqual, s, "Position: (12degrees,34minutes,56seconds).");


	std::map<std::string, char> m3 = {
			{"Celsius", 'C'},
			{"dollars", '$'},
	};
	s = "It's 45⁰ Celsius! You owe me 100 dollars!";
	testReplace(s, m3);
	DRAIN_TEST("replace: map", expectEqual, s, "It's 45⁰ C! You owe me 100 $!");


	std::map<std::string, std::string> m4 = {
			{"⁰", "degrees"},
			{"€", "euros"},
	};
	s = "It's 45⁰ Celsius! You owe me 100 €!";
	testReplace(s, m4);
	DRAIN_TEST("replace: map", expectEqual, s, "It's 45degrees Celsius! You owe me 100 euros!");

	// Trim, replace and split2
	DRAIN_TEST("trim: default", expectEqual, drain::StringTools::trim("  \t Hello \n"), "Hello");
	DRAIN_TEST("trim: custom chars", expectEqual, drain::StringTools::trim("--Hello--", "-"), "Hello");
	DRAIN_TEST("trim: nothing to trim", expectEqual, drain::StringTools::trim("Hello"), "Hello");
	DRAIN_TEST("trim: all trimmed", expectEqual, drain::StringTools::trim("   "), "");

	{
		std::string result;
		drain::StringTools::replace("Hello, world!", "world", "globe", result);
		DRAIN_TEST("replace: substring", expectEqual, result, "Hello, globe!");
		drain::StringTools::replace("aaa", "a", "bb", result);
		DRAIN_TEST("replace: all occurrences", expectEqual, result, "bbbbbb");
		drain::StringTools::replace("Hello", "xyz", "q", result);
		DRAIN_TEST("replace: no match", expectEqual, result, "Hello");
	}

	{
		double d = 0.0;
		std::string str;
		drain::StringTools::split2("12.5,abc", d, str, ',');
		DRAIN_TEST("split2: double", expectEqual, d, 12.5);
		DRAIN_TEST("split2: string", expectEqual, str, "abc");
		drain::StringTools::split2("abc,12.5", str, d, ',');
		DRAIN_TEST("split2 reversed: string", expectEqual, str, "abc");
		DRAIN_TEST("split2 reversed: double", expectEqual, d, 12.5);
	}

}


template <class T>
void splitDemo(const std::string & str, const std::string & sep, const std::string & trim){
	//std::cout << "split() to " << typeid(typename T::value_type).name() << '\n';
	T container;
	drain::StringTools::split(str, container, sep, trim);
	for (typename T::const_iterator it = container.begin(); it!=container.end(); ++it){
		std::cout << "'" << *it << "', ";
	}
	std::cout << '\n';
	std::cout << '\n';
}

void replaceDemo(int argc, char **argv){

	//std::string input(argv[1]);

	std::map<std::string, std::string> m;

	std::list<std::string> entry;
	for (int i = 2; i < argc; ++i) {
		drain::StringTools::split(argv[i], entry, "=");
		std::cout << '\t' << entry.front() << ':' << entry.back() << '\n';
		m[entry.front()] = entry.back();
	}

	std::string input;
	drain::StringTools::replace(argv[1], m, input);
	std::cout << input << '\n';

}

int main(int argc, char **argv){

	const char *s  = "Hello, world!,\rWell";
	const char *p1 = ",";
	const char *p2 = " \t\n\r";

	std::map<std::string, std::string> m;


	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	switch (argc) {
	case 4:
		p2 = argv[3];
		// no break
	case 3:
		p1 = argv[2];
		// no break
	case 2:
		s  = argv[1];
		break;
	case 1:
			std::cerr << "Replace string within string, or assign to sequences (list, set and vectors)" << std::endl;
			run_tests();
			std::cerr << "Usage:\n  "   << argv[0] << " <string> <from> <to>   ..." << std::endl;
			std::cerr << "Usage:\n  "   << argv[0] << " <string> <separator> <trim>   ..." << std::endl;
			std::cerr << "Example:\n  " << argv[0] << " 'Hello, world!' 'world' 'globe'" << std::endl;
			std::cerr << "Example:\n  " << argv[0] << " ' Hello,\t world! ' ',' ' \t\n'" << std::endl;
			break; //return 1;
	default:
			replaceDemo(argc, argv);
			return 0;

	}

	std::cout << "String: '" << s << "'\n";
	std::cout << "    p1: '" << p1 << "'\n";
	std::cout << "    p2: '" << p2 << "'\n";


	/*
	if (argc == 4){
		std::cout << "Three arguments, running str replace:\n";
		//std::string str(argv[1]);
		std::cout << drain::StringTools::replace(argv[1], argv[2], argv[3]) << '\n';
		return 0;
	}
	*/

	//for (int i = 1; i < argc; ++i) {

	std::string s2; //  = drain::StringTools::replace(s, p1, p2);
	drain::StringTools::replace(s, p1, p2, s2);
	std::cout << "Replaced: => '" << s2 << "'\n";
	//std::cout << str.replace(str, "world", "123") << std::endl;

	std::cout << "Trim only, trimChars='" << p2 << "'\n\t'" << drain::StringTools::trim(s, p2) << "'\n";
	std::cout << "Trim only (list<string> of 1 elem)\n";
	splitDemo<std::list<std::string> >(s, "", p2);

	std::cout << "Split (no trim)\n";
	splitDemo<std::list<std::string> >(s, p1, "");

	//exit(0);

	std::cout << "Split & trim\n";
	splitDemo<std::list<std::string> >(s, p1, p2);

	double d;
	//std::string s2;
	std::cout << "Split to double & string\n";
	drain::StringTools::split2(s, d, s2, p1);
	std::cout << d << ", '" << s2 << "'\n\n";

	std::cout << "Split to string & double\n";
	drain::StringTools::split2(s, s2, d, p1);
	std::cout << "'" << s2 << "', " << d << "\n\n";

	exit(0);

	std::cout << "split to list<int>:\n";
	splitDemo<std::list<int> >(s, p1, p2);

	std::cout << "split to list<double>:\n";
	splitDemo<std::list<double> >(s, p1, p2);

	/*
	std::cout << "\nstd::set:\n";
	splitDemo<std::set<int> >(s);
	splitDemo<std::set<double> >(s);
	splitDemo<std::set<std::string> >(s);

	std::cout << "\nstd::vector:\n";
	splitDemo<std::vector<int> >(s);
	splitDemo<std::vector<double> >(s);
	splitDemo<std::vector<std::string> >(s);
	*/

	//}


	return 0;
}
