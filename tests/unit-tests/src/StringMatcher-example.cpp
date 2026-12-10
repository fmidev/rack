/*

    Copyright 2001 - 2017  Markus Peura, Finnish Meteorological Institute (First.Last@fmi.fi)


    This file is part of Drain for C++.

    Rack is free software: you can redistribute it and/or modify
    it under the terms of the GNU Lesser Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    any later version.

    Drain is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU Lesser Public License for more details.

    You should have received a copy of the GNU General Public License
    along with Drain.  If not, see <http://www.gnu.org/licenses/>.

 */
 
/*

 REQUIRE: drain/{RegExp,Sprinter,StringTools}.cpp
 REQUIRE: drain/util/{StringMatcher,StringMatcherList}.cpp

 */


#include <drain/util/StringMatcherList.h>
#include <drain/util/ValueScaling.h>
#include <drain/util/Test.h>
#include <cstring>

// under constr...
class QuantityConf { // : public std::map<unsigned char, drain::Scaling> {

public:

	// QuantityConf(){};

	/// Common name for all quantities sharing this conf
	std::string label;

	typedef drain::StringMatcherList<drain::StringMatcher> group_t;

	group_t quantityGroup;

	drain::Range<double> range;

	std::map<unsigned char, drain::ValueScaling> encodings;
	// drain::ValueScaling scaling;

};

static const QuantityConf configuration = {
	"label",
	{"m", "mm", "µm", "nm"},
	{-32.0, 75.0},
	{
		{'C', {0.5, -32.0}},
		{'S', {0.001, -378.68}}
	}
};


class MyClass : public drain::StringMatcher {
public:


	MyClass(const std::string & key="", const std::string & standardName="", const std::string & longName="") :
		drain::StringMatcher(key), standard_name(standardName), long_name(longName) {
		// TODO: extract standardName from long? Or vice versa...
	}


	MyClass(const char *key, const char *standardName="", const char *longName="") :
		drain::StringMatcher(key), standard_name(standardName), long_name(longName) {
		// TODO: extract standardName from long? Or vice versa...
	}

	inline
	void setStandardName(const std::string & name){
		standard_name = name;
	}

	inline
	const std::string &	getStandardName() const {
		return standard_name;
	}

	inline
	void setLongName(const std::string & name){
		long_name = name;
	}

	inline
	const std::string & getLongName() const {
		return long_name;
	}

protected:

	std::string standard_name;
	std::string long_name;

};


void run_tests(){

	drain::StringMatcher literal("m");
	DRAIN_TEST("literal: match", expectTrue, literal == "m");
	DRAIN_TEST("literal: no match", expectFalse, literal == "mm");
	DRAIN_TEST("literal: value", expectEqual, literal.value, "m");

	drain::StringMatcher hexMatcher;
	hexMatcher.set("^[0-9a-fA-F]{2}$");
	DRAIN_TEST("regExp: match", expectTrue, hexMatcher == "3f");
	DRAIN_TEST("regExp: match upper case", expectTrue, hexMatcher == "A0");
	DRAIN_TEST("regExp: too long", expectFalse, hexMatcher == "3f0");
	DRAIN_TEST("regExp: invalid char", expectFalse, hexMatcher == "xy");
	DRAIN_TEST("regExp: test()", expectTrue, hexMatcher.test("00"));

	drain::StringMatcher copy(hexMatcher);
	DRAIN_TEST("copy: equal", expectTrue, copy == hexMatcher);
	DRAIN_TEST("copy: works", expectTrue, copy == "ff");
	DRAIN_TEST("literal != regExp", expectFalse, literal == hexMatcher);

	drain::StringMatcherList<MyClass> unitSelector = {"m", "mm", "µm", "nm", "[dhk]m"};
	DRAIN_TEST("list: size", expectEqual, unitSelector.size(), 5);
	DRAIN_TEST("list: literal", expectTrue, unitSelector.test("nm", false));
	DRAIN_TEST("list: non-ASCII literal", expectTrue, unitSelector.test("µm", false));
	DRAIN_TEST("list: regExp", expectTrue, unitSelector.test("km", false));
	DRAIN_TEST("list: no match", expectFalse, unitSelector.test("xm", false));

	drain::StringMatcherList<MyClass> empty;
	DRAIN_TEST("empty list: default true", expectTrue, empty.test("anything", true));
	DRAIN_TEST("empty list: default false", expectFalse, empty.test("anything", false));
	DRAIN_TEST("empty list: isSet", expectFalse, empty.isSet());

	MyClass km3 = {"m", "meter", "Meter as defined in ISO-IEEE-xyz"};
	DRAIN_TEST("subclass: matches", expectTrue, km3 == "m");
	DRAIN_TEST("subclass: standard name", expectEqual, km3.getStandardName(), "meter");
	DRAIN_TEST("subclass: long name", expectEqual, km3.getLongName(), "Meter as defined in ISO-IEEE-xyz");

	drain::StringMatcherList<MyClass> unitSelector3 = {{"a", "aatu"}, {"b", "beetu"}};
	DRAIN_TEST("list of subclass: size", expectEqual, unitSelector3.size(), 2);
	DRAIN_TEST("list of subclass: retrieve", expectEqual, unitSelector3.retrieve("b").getStandardName(), "beetu");
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	MyClass km1 = {"m"};
	MyClass km2 = {"m", "meter"};
	MyClass km3 = {"m", "meter", "Meter as defined in ISO-IEEE-xyz"};
	// MyClass km4 = {"m", "meter", "Meter as defined in ISO-IEEE-xyz", "fail"}; // fail (OK!)

	drain::StringMatcher hexMatcher;
	hexMatcher.set("^[0-9a-fA-F]{2}$");



	//drain::StringMatcherList<drain::StringMatcher> unitSelector = {
	drain::StringMatcherList<MyClass> unitSelector = {
			"m", "mm", "µm", "nm", "[dhk]m"
	};

	std::list<MyClass> unitSelector2 =  {
			{"A"},
			{"B", "betri"},
			{"C", "cetri", "selitys"}
			//"m", "mm", "µm", "nm", "[dhk]m"
	};

	drain::StringMatcherList<MyClass> unitSelector3 = {
			{"a", "aatu"},
			{"b", "beetu"}
			//"m", "mm", "µm", "nm", "[dhk]m"
	};


	/*
	unitSelector.setKeys("å");
	unitSelector.setKeys("m", "mm", "µm", "nm");
	unitSelector.addKey("[dhk]m");
	*/

	if (argc == 1){
		std::cerr << "Test input for 'hexMatcher' and 'unitSelector'\n";
		std::cerr << "  hexMatcher accepts 2-char hexadecimal codes: " << hexMatcher << " ...\n";
		std::cerr << "  unitSelector accepts metric units: " << unitSelector << '\n';
		std::cerr << "In addition, a matcher can be given as argument -m <string> and ot will be added to the end of args\n";
		std::cerr << "Usage:\n  "   << argv[0] << " <string>    ...\n";
		//std::cerr << "Example:\n  " << argv[0] << " 'Hello, world!' 'world' 'globe'" << std::endl;
		//std::cerr << "Example:\n  " << argv[0] << " ' Hello,\t world! ' ',' ' \t\n'" << std::endl;
		return 0;
	}


	int result = 1;
	for (int i = 1; i < argc; ++i) {

		if (hexMatcher == argv[i]){
			std::cerr << "hexMatcher \taccepted '" << argv[i] << "'\n";
			result = 0;
		}

		if (unitSelector.test(argv[i], false)){
			std::cerr << "unitSelector \taccepted '" << argv[i] << "'\n";
			result = 0;
		}

		//unitSelector.

	}

	return 0;
}
