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
	const std::string &	getStandardName(){
		return standard_name;
	}

	inline
	void setLongName(const std::string & name){
		long_name = name;
	}

	inline
	const std::string & getLongName(){
		return long_name;
	}

protected:

	std::string standard_name;
	std::string long_name;

};


int main(int argc, char **argv){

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
