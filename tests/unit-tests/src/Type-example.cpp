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

  REQUIRE: drain/{Log,RegExp,Sprinter,TextStyleVT100,TypeUtils}.cpp
  RE QUIRE: drain/util/{Log,RegExp,Sprinter,TextStyleVT100,TypeUtils}.cpp
  g+  -I. drain/examples/Type-example.cpp drain/util/{Type,RegExp,Sprinter,Log}.cpp -o Type-example

 */

#include <cstring>
#include <iostream>
#include <sstream>

#include <drain/Log.h>
#include <drain/TypeName.h>
#include <drain/Type.h>
#include <drain/TypeUtils.h>
#include <drain/util/Test.h>

using namespace std;
using namespace drain;

#include <limits>
#include <typeinfo>
#include <stdlib.h>

//#include <pair>
#include <list>


// NOTE: see newer DictionaryPtr example!

// Under development!
template <class T>
class TypeDict {

public:

	typedef std::pair<const std::type_info *, T> entry_t;

	typedef std::list<entry_t> list_t;

	list_t dictionary;

	inline
	void add(const std::type_info & t, const T & key){
		dictionary.push_back(entry_t(&t, key));
	}

	const std::type_info & getValue(const T & key) const {
		for (typename list_t::const_iterator it = dictionary.begin(); it != dictionary.end(); ++it){
			if (it->first == &key)
				return *(it->second);
		}
		return typeid(void);
	}

	const std::type_info & getKey(const T & value) const {
		for (typename list_t::const_iterator it = dictionary.begin(); it != dictionary.end(); ++it){
			if (it->second == value)
				return *it->first;
		}
		return typeid(void);
	}


};







class superInfo {

public:

	typedef std::string value_t;

	/**
	 *  \tparam N - is numeric
	 *  \tparam T - is integer
	 *  \tparam S - is signed
	 */
	template <bool N, bool T, bool S> //, std::string STR = "">
	struct numInfo { //: protected numInfoBase {
		static std::string s;
	};

	/**
	 *  \tparam S - type to be analyzed (argument)
	 *  \tparam T - return type  (practically value_t)
	 */
	template <class S, class T>
	static
	T callback(){
		//const std::type_info & t = typeid(S);

		typedef std::numeric_limits<S> nlim;
		return numInfo<nlim::is_specialized, nlim::is_integer, nlim::is_signed>::s;

	}



	/*
	if (s.empty()){
		std::stringstream sstr;
		if (std::numeric_limits<S>::is_specialized){
			if (std::numeric_limits<S>::is_integer)
				if (std::numeric_limits<S>::is_signed)
					sstr <<   "signed integer";
				else
					sstr << "unsigned integer";
			else
				sstr << "float";
		}
		else {
			sstr << " non-numeric";
		}
		sstr << " (" << (8 * sizeGetter::callback<S, std::size_t>()) << "b)";
		s = sstr.str();
	}
	return s;
	 */


};

// Default: non-numeric (N==false)
template <bool N, bool T, bool S>
std::string superInfo::numInfo<N,T,S>::s("non-numeric");

// Numeric, float
template <bool S>
struct superInfo::numInfo<true,false,S> {
	static std::string s;
};

template <bool S>
std::string superInfo::numInfo<true,false,S>::s("float");

// Numeric, integer
template <bool S>
struct superInfo::numInfo<true,true,S> {
	static std::string s; //("non-numeric");
};

template <>
std::string superInfo::numInfo<true,true,true>::s("signed integer");

template <>
std::string superInfo::numInfo<true,true,false>::s("unsigned integer");


// NOTE: see newer DictionaryPtr example!

/*
template<class T1, class T2, int I>
class A {};            // primary template

template<class T, int I>
class A<T, T*, I> {};  // #1: partial specialization where T2 is a pointer to T1
*/



template <class T>
std::string str(const T & x){
	std::stringstream sstr;
	sstr << x;
	return sstr.str();
}

/// Checks the Type class: conversions, type characters, limits and guessing a type from a string
void run_tests(){

	// Default and bool
	{
		Type t;
		DRAIN_TEST("default: output", expectEqual, str(t), "*@");
		t.setType<bool>();
		DRAIN_TEST("bool: output", expectEqual, str(t), "B@");
		DRAIN_TEST("bool: type", expectTrue, ((const std::type_info &)t == typeid(bool)));
	}

	// Inbound conversions: to Type from other types
	{
		Type t;
		t = typeid(double);
		DRAIN_TEST("from type_info", expectEqual, (char)t, 'd');
		t = 'S';
		DRAIN_TEST("from char", expectTrue, ((const std::type_info &)t == typeid(unsigned short)));
		t = "C";
		DRAIN_TEST("from C string", expectTrue, ((const std::type_info &)t == typeid(unsigned char)));
		t = std::string("f");
		DRAIN_TEST("from std::string", expectTrue, ((const std::type_info &)t == typeid(float)));
		t = Type('s');
		DRAIN_TEST("from Type", expectTrue, ((const std::type_info &)t == typeid(short)));
	}

	// Outbound conversions: from Type to other types
	{
		Type t('S');
		const char c = t;
		DRAIN_TEST("to char", expectEqual, c, 'S');
		const std::string s = t;
		DRAIN_TEST("to string", expectEqual, s, "S");
		const std::type_info & info = t;
		DRAIN_TEST("to type_info", expectTrue, (info == typeid(unsigned short)));
	}

	// Type characters
	DRAIN_TEST("type char: char", expectEqual, Type::getTypeChar(typeid(char)), 'c');
	DRAIN_TEST("type char: unsigned char", expectEqual, Type::getTypeChar(typeid(unsigned char)), 'C');
	DRAIN_TEST("type char: short", expectEqual, Type::getTypeChar(typeid(short)), 's');
	DRAIN_TEST("type char: unsigned short", expectEqual, Type::getTypeChar(typeid(unsigned short)), 'S');
	DRAIN_TEST("type char: int", expectEqual, Type::getTypeChar(typeid(int)), 'i');
	DRAIN_TEST("type char: unsigned int", expectEqual, Type::getTypeChar(typeid(unsigned int)), 'I');
	DRAIN_TEST("type char: long", expectEqual, Type::getTypeChar(typeid(long)), 'l');
	DRAIN_TEST("type char: unsigned long", expectEqual, Type::getTypeChar(typeid(unsigned long)), 'L');
	DRAIN_TEST("type char: float", expectEqual, Type::getTypeChar(typeid(float)), 'f');
	DRAIN_TEST("type char: double", expectEqual, Type::getTypeChar(typeid(double)), 'd');
	DRAIN_TEST("type char: bool", expectEqual, Type::getTypeChar(typeid(bool)), 'B');
	DRAIN_TEST("type char: string", expectEqual, Type::getTypeChar(typeid(std::string)), '#');
	DRAIN_TEST("type char: void", expectEqual, Type::getTypeChar(typeid(void)), '*');

	// Properties of the types
	{
		struct Row { char c; const char *simple; const char *complex; bool isSigned; bool isInt; double min; double max; size_t size; };
		const Row rows[] = {
				{'c', "char",   "signed char (8b)",      true,  true,  -128.0, 127.0, 1},
				{'C', "uint8",  "unsigned char (8b)",    false, true,  0.0, 255.0, 1},
				{'s', "int16",  "signed integer (16b)",  true,  true,  -32768.0, 32767.0, 2},
				{'S', "uint16", "unsigned integer (16b)", false, true, 0.0, 65535.0, 2},
				{'i', "int32",  "signed integer (32b)",  true,  true,  -2147483648.0, 2147483647.0, 4},
				{'I', "uint32", "unsigned integer (32b)", false, true, 0.0, 4294967295.0, 4},
				{'l', "int64",  "signed integer (64b)",  true,  true,  -9223372036854775808.0, 9223372036854775807.0, 8},
				{'L', "uint64", "unsigned integer (64b)", false, true, 0.0, 18446744073709551615.0, 8},
				{'f', "float",  "float (32b)",           true,  false, -std::numeric_limits<float>::max(), std::numeric_limits<float>::max(), 4},
				{'d', "double", "float (64b)",           true,  false, -std::numeric_limits<double>::max(), std::numeric_limits<double>::max(), 8},
		};
		for (const Row & r : rows){
			const Type t(r.c);
			const std::string key(1, r.c);
			DRAIN_TEST(key + ": simple name",  expectEqual, Type::call<simpleName>(t), r.simple);
			DRAIN_TEST(key + ": complex name", expectEqual, Type::call<complexName>(t), r.complex);
			DRAIN_TEST(key + ": signed",       expectEqual, (bool)Type::call<isSigned>(t), r.isSigned);
			DRAIN_TEST(key + ": integer",      expectEqual, (bool)Type::call<typeIsInteger>(t), r.isInt);
			DRAIN_TEST(key + ": min",          expectEqual, (Type::call<typeMin, double>(t)), r.min);
			DRAIN_TEST(key + ": max",          expectEqual, (Type::call<typeMax, double>(t)), r.max);
			DRAIN_TEST(key + ": size",         expectEqual, (Type::call<sizeGetter, size_t>(t)), r.size);
		}
	}

	// Limiter: values are clipped to the range of the type
	{
		typedef drain::typeLimiter<double> Limiter;
		Limiter::value_t limitChar = Type::call<Limiter>(typeid(char));
		DRAIN_TEST("limiter char: above", expectEqual, limitChar(300.0), 127.0);
		DRAIN_TEST("limiter char: below", expectEqual, limitChar(-300.0), -128.0);
		DRAIN_TEST("limiter char: inside, not rounded", expectEqual, limitChar(5.6), 5.6);
		Limiter::value_t limitByte = Type::call<Limiter>(typeid(unsigned char));
		DRAIN_TEST("limiter uchar: above", expectEqual, limitByte(300.0), 255.0);
		DRAIN_TEST("limiter uchar: below", expectEqual, limitByte(-3.0), 0.0);
	}

	// Guessing the type from a string. (Hexadecimal and empty strings: revised 2026, see TypeUtils::guessType.)
	DRAIN_TEST("guess: integer", expectEqual, Type::getTypeChar(TypeUtils::guessType("123")), 'i');
	DRAIN_TEST("guess: negative integer", expectEqual, Type::getTypeChar(TypeUtils::guessType("-5")), 'i');
	DRAIN_TEST("guess: large integer", expectEqual, Type::getTypeChar(TypeUtils::guessType("300")), 'i');
	DRAIN_TEST("guess: float", expectEqual, Type::getTypeChar(TypeUtils::guessType("1.5")), 'd');
	DRAIN_TEST("guess: exponent", expectEqual, Type::getTypeChar(TypeUtils::guessType("1e3")), 'd');
	DRAIN_TEST("guess: bool", expectEqual, Type::getTypeChar(TypeUtils::guessType("true")), 'B');
	DRAIN_TEST("guess: string", expectEqual, Type::getTypeChar(TypeUtils::guessType("abc")), '#');
	DRAIN_TEST("guess: hexadecimal", expectEqual, Type::getTypeChar(TypeUtils::guessType("0x1F")), 'i');
	DRAIN_TEST("guess: hexadecimal, capital X", expectEqual, Type::getTypeChar(TypeUtils::guessType("0XFF")), 'i');
	DRAIN_TEST("guess: negative hexadecimal", expectEqual, Type::getTypeChar(TypeUtils::guessType("-0x10")), 'i');
	DRAIN_TEST("guess: large hexadecimal", expectEqual, Type::getTypeChar(TypeUtils::guessType("0xFFFFFFFF")), 'l');
	DRAIN_TEST("guess: incomplete hexadecimal is a string", expectEqual, Type::getTypeChar(TypeUtils::guessType("0x")), '#');
	DRAIN_TEST("guess: invalid hexadecimal is a string", expectEqual, Type::getTypeChar(TypeUtils::guessType("0xZZ")), '#');
	DRAIN_TEST("guess: empty string is a string (with a warning)", expectEqual, Type::getTypeChar(TypeUtils::guessType("")), '#');
	DRAIN_TEST("guess: blank string is a string (with a warning)", expectEqual, Type::getTypeChar(TypeUtils::guessType("  ")), '#');

	{
		long long int value = 0;
		DRAIN_TEST("hex: parse", expectTrue, TypeUtils::parseHexadecimal("0x1F", value));
		DRAIN_TEST("hex: value", expectEqual, value, 31);
		DRAIN_TEST("hex: parse lower case", expectTrue, TypeUtils::parseHexadecimal("0xff", value));
		DRAIN_TEST("hex: lower case value", expectEqual, value, 255);
		DRAIN_TEST("hex: parse negative", expectTrue, TypeUtils::parseHexadecimal("-0x10", value));
		DRAIN_TEST("hex: negative value", expectEqual, value, -16);
		DRAIN_TEST("hex: parse large", expectTrue, TypeUtils::parseHexadecimal("0xFFFFFFFF", value));
		DRAIN_TEST("hex: large value", expectEqual, value, 4294967295LL);
		value = 99;
		DRAIN_TEST("hex: decimal is not hex", expectFalse, TypeUtils::parseHexadecimal("12", value));
		DRAIN_TEST("hex: result unchanged", expectEqual, value, 99);
		DRAIN_TEST("hex: isHexadecimal", expectTrue, TypeUtils::isHexadecimal(" 0x1f "));
		DRAIN_TEST("hex: isHexadecimal, no digits", expectFalse, TypeUtils::isHexadecimal("0x"));
	}

	// Output
	{
		std::stringstream sstr;
		Type::toStreamFull(sstr, Type('d'));
		DRAIN_TEST("full output", expectEqual, sstr.str(), "d@");
	}

	// Helper classes of this example: numeric categories of types
	DRAIN_TEST("category: signed integer", expectEqual, (superInfo::numInfo<true, true, true>::s), "signed integer");
	DRAIN_TEST("category: unsigned integer", expectEqual, (superInfo::numInfo<true, true, false>::s), "unsigned integer");
	DRAIN_TEST("category: float", expectEqual, (superInfo::numInfo<true, false, true>::s), "float");
	DRAIN_TEST("category: non-numeric", expectEqual, (superInfo::numInfo<false, true, false>::s), "non-numeric");

	TypeDict<int> dict;
	dict.add(typeid(int), 123);
	DRAIN_TEST("TypeDict: key by value", expectTrue, (dict.getKey(123) == typeid(int)));
	DRAIN_TEST("TypeDict: unknown value", expectTrue, (dict.getKey(456) == typeid(void)));
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	superInfo::numInfo<false, true, false> m;
	std::cout << m.s << '\n';

	superInfo::numInfo<true, false, true> m2;
	std::cout << m2.s << '\n';

	superInfo::numInfo<false, true, true> m3;
	std::cout << m3.s << '\n';

	std::cout << "ComplexName:" << complexName::callback<char, const std::string &>() << '\n';

	TypeDict<int> dict;
	dict.add(typeid(int), 123);

	const std::type_info & t0 = dict.getKey(123);
	cout << "t=" << t0.name() << endl;

	if (argc <= 1){
		cout << "Sets type according to given character codes.\n";
		cout << "Usage:\n  " << argv[0] << " test\n";
		cout << "Usage:\n  " << argv[0] << " <type-char> [<type-char> <type-char> ... ]\n";
		cout << "Example:\n  " << argv[0] << " s f   X=fail \n";
		cout << "Example:\n  " << argv[0] << " s S c C i I l L  f d  \n";

		cout << "Type (unset):\n";
		Type t;
		cout << t << endl;

		cout << "Set type to bool:\n";
		t.setType<bool>();
		cout << t << endl;

		cout << "Examples of inbound conversions (from other types to Type):\n";
		t = typeid(double);
		cout << t << endl;

		t = 'S';
		cout << t << endl;

		t = "C";
		cout << t << endl;

		t = string("f");
		cout << t << endl;

		t = Type('s');
		cout << t << endl;

		cout << endl;

		cout << "Examples of outbound conversions (from Type to other types):\n";
		char c = t;
		cout << c << endl;
		string s = t;
		cout << s << endl;
		const type_info & info = t;
		cout << info.name() << endl;

		return 1;
	}


	Type t;
	t = typeid(char);


	for (int i=1; i<argc; ++i){

		// Consider int/flags flexibility -> "True", "FALSE", force-signed -1278, minimize 252 -> char
		const std::type_info & info = TypeUtils::guessType(argv[i]);

		if (info == typeid(std::string)){
			t = argv[i];
			std::cout << "Setting type to: " << t << std::endl;
		}
		else {
			t = info;
			std::cout << "Guessing type: " << t << std::endl;
		}

		Type::toStreamFull(std::cout, t);
		std::cout << '\n';

		/// Consider moving to TypeUtils ?
		std::cout << "Info:\n";
		std::cout << "\t Name:     " << Type::call<nameGetter>(t) << '\n';
		std::cout << "\t SimpleName:"<< Type::call<simpleName>(t) << '\n';
		std::cout << "\t ComplexName:" << Type::call<complexName>(t) << '\n';
		std::cout << "\t Signed:   " << Type::call<isSigned>(t) << '\n';
		std::cout << "\t Integral: " << Type::call<typeIsInteger>(t) << '\n';
		std::cout << "\t MinL: "     << Type::call<typeMin, long int>(t) << '\n';
		std::cout << "\t MinD: "     << Type::call<typeMin, double>(t) << '\n';
		std::cout << "\t MaxL: "     << Type::call<typeMax, long int>(t) << '\n';
		std::cout << "\t MaxUL: "    << Type::call<typeMax, unsigned long int>(t) << '\n';
		std::cout << "\t MaxD: "     << Type::call<typeMax, double>(t) << '\n';
		//std::cout << "\t Max: " << Type::call<typeMin, double>(t) << '\n';
		//std::cout << Type::call<limiter, bool>(t) << '\n';
		//std::cout << Type::call<limiter, double (*)(double)>(t) << '\n';

		if (info != typeid(std::string)){
			typedef drain::typeLimiter<double> Limiter;
			Limiter::value_t limit = Type::call<Limiter>(typeid(char));
			std::cout << "Limiting to signed char: " << argv[i] << "\t -> " << limit(atof(argv[i])) << '\n';
		}

		std::cout << '\n';

	}

	return 0;
}
