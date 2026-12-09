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
 REQUIRE: drain/{Caster,Castable,FlexibleVariable,Log,RegExp,Sprinter,StringTools,TextStyleVT100,TypeUtils,Variable,VariableBase}.cpp
 REQUIRE: drain/util/{SelectorXML,StyleXML,XML}.cpp

 g+ + -I. drain/examples/TreeHTML-example.cpp drain/util/{Log,Caster,Castable,JSONwriter,StringTools,TreeXML,RegExp}.cpp    -o TreeHTML-example
 */
#include <iostream>
#include <cassert>

#include <drain/Log.h>
//#include <drain/StringBuilder.h>
#include <drain/Converter.h>
#include <drain/StringTools.h>

// #include <drain/util/EnumUtils.h>
#include <drain/util/ClassXML.h>
#include <drain/util/SelectorXML.h>
#include <drain/util/XML.h>
#include <drain/util/Test.h>
#include <sstream>
#include <cstring>


namespace drain {


enum SvgExample {
	UNDEFINED=XML::UNDEFINED,
	CIRCLE,
	IMAGE,
	PATH,
	POLYGON,
	RECT,
	TEXT,
};

}

//template <>
DRAIN_ENUM_DICT(drain::SvgExample) = {
		DRAIN_ENUM_ENTRY(SvgExample, UNDEFINED),
		DRAIN_ENUM_ENTRY(SvgExample, CIRCLE),
		DRAIN_ENUM_ENTRY(SvgExample, POLYGON),
		DRAIN_ENUM_ENTRY(SvgExample, RECT),
};

DRAIN_ENUM_OSTREAM(drain::SvgExample);


namespace drain {

DRAIN_ENUM_CONV(drain::SvgExample);

}





template <class T>
std::string toStr(const T & x){
	std::stringstream sstr;
	sstr << x;
	return sstr.str();
}

void run_tests(){

	using drain::Test;
	typedef drain::SvgExample Svg;
	typedef drain::PseudoClassCSS Pseudo;

	// Enum wrapper: a string value of an enum
	{
		drain::StringWrapper<Svg> w;
		DRAIN_TEST("wrapper: initially empty", expectEqual, toStr(w), "");
		w.set(Svg::CIRCLE);
		DRAIN_TEST("wrapper: enum value", expectEqual, toStr(w), "CIRCLE");
		w.set(Svg::IMAGE);
		DRAIN_TEST("wrapper: enum value missing in dict is not stored", expectEqual, toStr(w), "");
		w.set("POLYGON");
		DRAIN_TEST("wrapper: string value", expectEqual, toStr(w), "POLYGON");
		w.set(Svg::UNDEFINED);
		DRAIN_TEST("wrapper: UNDEFINED", expectEqual, toStr(w), "UNDEFINED");
	}

	// Enum conversion from string
	{
		Svg e(Svg::UNDEFINED);
		drain::Converter<Svg>::convert("POLYGON", e);
		DRAIN_TEST("convert: string to enum", expectEqual, (int)e, (int)Svg::POLYGON);
	}

	// Selectors: type, class, pseudo-class
	{
		drain::SelectXML<Svg> selector(Svg::CIRCLE);
		DRAIN_TEST("selector: type", expectEqual, selector.str(), "CIRCLE");

		selector.set(Svg::POLYGON);
		DRAIN_TEST("selector: set type", expectEqual, selector.str(), "POLYGON");

		// Unknown string is accepted as a class
		selector.set("RANDOM");
		DRAIN_TEST("selector: unknown string as class", expectEqual, selector.str(), "POLYGON.RANDOM");

		drain::ClassXML cls("MAIN");
		DRAIN_TEST("class: value", expectEqual, toStr(cls), "MAIN");

		selector.set(Svg::RECT, cls);
		DRAIN_TEST("selector: type and class", expectEqual, selector.str(), "RECT.MAIN");

		// Assigning the class two times: the former (object) applies, the later (string) is overridden
		cls.set("MY_CLS");
		selector.set("POLYGON", cls);
		DRAIN_TEST("selector: class object overrides string", expectEqual, selector.str(), "RECT.MY_CLS");

		drain::SelectXML<Svg> selector2(Svg::RECT, cls, Pseudo::visited);
		DRAIN_TEST("selector: type, class and pseudo-class", expectEqual, selector2.str(), "RECT.MY_CLS:visited");

		selector2.set(Pseudo::disabled);
		DRAIN_TEST("selector: replace pseudo-class", expectEqual, selector2.str(), "RECT.MY_CLS:disabled");

		Pseudo pseudo(Pseudo::link);
		selector2.set(pseudo);
		DRAIN_TEST("selector: pseudo-class variable", expectEqual, selector2.str(), "RECT.MY_CLS:link");

		drain::SelectXML<Svg> selector3(cls);
		DRAIN_TEST("selector: class only", expectEqual, selector3.str(), ".MY_CLS");
	}
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	// typedef drain::CLS calsa;
	// drain::EnumWrapper<drain::PseudoClassCSS,true> wrapper(drain::PseudoClassCSS::hover);
	drain::StringWrapper<drain::PseudoClassCSS> wrapper;
	std::cout << wrapper << std::endl;

	drain::StringWrapper<drain::SvgExample> wrapper2;
	std::cout << "UNDEFINED? " << wrapper2 << std::endl;
	wrapper2.set(drain::SvgExample::CIRCLE);
	std::cout << "CIRCLE? " << wrapper2 << std::endl;
	wrapper2.set(drain::SvgExample::IMAGE);
	std::cout << "IMAGE? " << wrapper2 << " (forgotten)" << std::endl;
	wrapper2.set("POLYGON");
	std::cout << "POLYGON? " << wrapper2 << std::endl;
	wrapper2.set(drain::SvgExample::UNDEFINED);
	std::cout << "UNDEFINED? " << wrapper2 << std::endl;

	drain::SvgExample circ(drain::SvgExample::UNDEFINED);
	drain::Converter<drain::SvgExample>::convert("POLYGON", circ);
	std::cout << "Reverse: " << circ << std::endl;

	// int i = PseudoClassCSS::hover;
	// assert(("void helps to avoid 'unused value' warning"), 12 * 2 == 4);
	// assert((("void helps to avoid 'unused value' warning"), 12 * 2 == 4));

	// assert((void("void helps to avoid 'unused value' warning"), 12 * 2 == 4));
	// std::cout << "Checkpoint #2\n";
	// assert((010 + 010 == 11) && "Yet another way to add an assert message");
	// std::cout << "Checkpoint #3\n";


	drain::SelectXML<drain::SvgExample> selector(drain::SvgExample::CIRCLE);
	std::cout << selector << std::endl;
	assert(selector.str() == "CIRCLE");

	selector.set(drain::SvgExample::POLYGON);
	std::cout << selector << std::endl;
	assert(selector.str() == "POLYGON");

	/*
	std::cout << drain::Enum<drain::SvgExample>::getKey(drain::SvgExample::CIRCLE, true) << std::endl;
	std::cout << drain::Enum<drain::SvgExample>::getKey(drain::SvgExample::CIRCLE, false) << std::endl;
	std::cout << drain::Enum<drain::SvgExample>::getKey(drain::SvgExample::IMAGE, true) << std::endl;
	std::cout << drain::Enum<drain::SvgExample>::getKey(drain::SvgExample::IMAGE, false) << std::endl;
	*/

	try {
		selector.set("RANDOM");
		std::cout << selector << '?' << std::endl;
		assert(selector.str() == "POLYGON.RANDOM");
	}
	catch (const std::exception & e){
		std::cout << "Raised exception, ok!" << std::endl;
	}

	drain::ClassXML cls1("MAIN");
	std::cout << cls1 << std::endl;
	assert(cls1 == "MAIN");

	selector.set(drain::SvgExample::RECT, cls1);
	std::cout << selector << std::endl;
	assert(selector.str() == "RECT.MAIN");

	// This is kind of bad: assigning class two times – the later applies.
	cls1.set("MY_CLS");
	selector.set("POLYGON", cls1); // cls1 overrides
	std::cout << selector << std::endl;
	assert(selector.str() == "RECT.MY_CLS");

	drain::SelectXML<drain::SvgExample> selector2(drain::SvgExample::RECT, cls1, drain::PseudoClassCSS::visited);
	std::cout << selector2 << std::endl;
	assert(selector2.str() == "RECT.MY_CLS:visited");

	selector2.set(drain::PseudoClassCSS::disabled);
	std::cout << selector2 << std::endl;
	assert(selector2.str() == "RECT.MY_CLS:disabled");


	drain::PseudoClassCSS pseudoClass(drain::PseudoClassCSS::link);
	selector2.set(pseudoClass);
	std::cout << selector2 << std::endl;
	assert(selector2.str() == "RECT.MY_CLS:link");


	drain::SelectXML<drain::SvgExample> selector3(cls1);
	std::cout << selector3 << std::endl;
	assert(selector3.str() == ".MY_CLS");



	/*
	if (argc==1){
		std::cerr << "Usage:   " << argv[0] << " <keychars> <sample-string>  <key>=<value> <key2>=<value2> ..." << endl;
		std::cerr << "Example: " << argv[0] << " '[a-zA-Z0-9]+'  'Hello, ${e} and ${pi}! My name is ${x}.'  e=world  x=test" << endl;
		return 1;
	}
	*/

	return 0;

}


/// A wrapper marking string an CSS effect
class OLD_PseudoClassCSS { //  : public EnumWrapper<PseudoClassCSS,false> {

public:

	/*

	inline
	OLD_PseudoClassCSS(const std::string & s=""){
		set(s);
	};

	/// All the other constructors, including default constructor.
	template <typename T>
	inline
	OLD_PseudoClassCSS(const T & x){
		set(x);
	};

	inline
	PseudoClassCSS(const PseudoClassCSS & e) : std::string(e){};

	inline
	PseudoClassCSS(const char *s) : std::string(s){};

	inline
	PseudoClassCSS(const PseudoClassCSS & x) : std::string(drain::Enum<PseudoClassCSS>::dict.getKey(x)){};

	template <typename T>
	inline
	PseudoClassCSS(const T & x) : std::string(drain::Enum<PseudoClassCSS>::dict.getKey(x)){
	};

	inline
	void set(const std::string & s=""){
		*this = s;
	};

	inline
	void set(const PseudoClassCSS & e){
		*this = e;
	};

	inline
	void set(const char *s){
		*this = s;
	};

	/// Set the value from the default dictionary.
	inline
	void set(const PseudoClassCSS & x){
		*this = drain::Enum<PseudoClassCSS>::dict.getKey(x);
	};

	/// Set the value from an other, user-defined dictionary.
	template <typename T>
	inline
	void set(const T & x){
		*this = std::string(drain::Enum<PseudoClassCSS>::dict.getKey(x));
	};
	*/

};


/// A wrapper marking string an CSS effect
/**
 *
 * \tparam E - enum type.
 *

template <typename E, bool STRICT=true>
class EnumWrapperFOO : public std::string {

public:

	inline
	EnumWrapperFOO(){}; // value? First enum? TODO: dict.getFirstKey,  dict.getFirstValue, / Entry
	//EnumWrapper(const std::string & s="") : std::string(s){};

	/// All the other constructors, including default constructor.
	template <typename T>
	inline
	EnumWrapperFOO(const T & x){
		set(x);
	};


	inline
	void set(const EnumWrapperFOO & e){
		assign(e);
	};

	/// Set the value from the default dictionary.
	inline
	void set(const E & e){
		// std::cerr << __FUNCTION__ << ':' << 's' << std::endl;
		assign(drain::Enum<E>::dict.getKey(e, false)); // consider true - if undefined (empty) is supported. Or STRICT here also?
	};

	/// Set a string value. If STRICT and value not found in dict, raise error
	inline
	void set(const std::string & s){
		// std::cerr << __FUNCTION__ << ':' << s << std::endl;
		if (STRICT){
			const E e = drain::Enum<E>::dict.getValue(s, false);
			assign(drain::Enum<E>::dict.getKey(e, false));
		}
		else {
			assign(s);
		}
	};


	/// Set a string value. If STRICT and value not found in dict, raise error
	inline
	void set(const char *s){
		// std::cerr << __FUNCTION__ << ':' << s << std::endl;
		if (STRICT){
			const E e = drain::Enum<E>::dict.getValue(s, false);
			assign(drain::Enum<E>::dict.getKey(e, false));
		}
		else {
			assign(s);
		}
	};


	/// Set the value from an other, user-defined dictionary.

	 *
	 *   - The enum dict must be defined.
	 *   - This function must be specialized with template <> .
	template <typename T>
	inline
	void set(const T & x){
		*this = std::string(drain::Enum<T>::dict.getKey(x, false));
	};


};

*/
