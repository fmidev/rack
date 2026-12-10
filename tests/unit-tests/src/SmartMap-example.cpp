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

REQUIRE: drain/{Castable,Caster,FlexibleVariable,Log,Reference,RegExp,Sprinter,StringTools,TextStyleVT100,TypeUtils,Variable,VariableBase}.cpp

 */
#include <iostream>
#include <stdexcept>
#include <vector>
#include <cassert>


#include <drain/SmartMapTools.h>
#include <drain/util/ReferenceMap.h>
#include <drain/util/VariableMap.h>
#include <drain/util/Test.h>
#include <cstring>





void info(const std::string & m){
	std::cout << "  size: "<< m.size() << '\n';
}


template <class T>
void info(const drain::SmartMap<T> & m){
	std::cout << "  size: "<< m.size() << '\n';
	//m.toJSON(std::cout);
	drain::Sprinter::toStream(std::cout, m, drain::Sprinter::jsonLayout);
}

// (A test specialisation of Sprinter::basicToStream<bool>, printing "Totta"/"Epätotta", was removed:
// in this program it changed the output of all bool values of the checks.)

/*
template <>
std::ostream & drain::Sprinter::basicToStream(std::ostream & ostr, const drain::Variable & x, const TypeLayout & myChars){
	if (myChars.prefix)
		ostr << '/' << myChars.prefix;
	x.valueToJSON(ostr);
	//ostr << x; //(x ? "Totta" : "Epätotta");
	if (myChars.suffix)
		ostr << '\\' << myChars.suffix;
	return ostr;
}
*/

/*
template <>
std::ostream & drain::Sprinter::toStream(std::ostream & ostr, const drain::Variable & x, const SprinterLayout & layout) {

	// Semi-kludge: imitate intended layout
	if (&layout == &Sprinter::jsonLayout){
		x.valueToJSON(ostr);
		return ostr;
	}
	else {
		return drain::Sprinter::basicToStream(ostr, x, "");
	}

}
*/
/*
template <>
inline
std::ostream & drain::Sprinter::toStream(std::ostream & ostr, const drain::Variable & x, const SprinterLayout & layout){
	return drain::Sprinter::toStream(ostr, (const drain::Castable &)x, layout);
}
*/


template <class M, bool STRICT=true>
static
void setCastableValues2(M & dst, const std::map<std::string,drain::FlexibleVariable> & refmap){
	for (const std::map<std::string,drain::FlexibleVariable>::value_type & entry: refmap){
		drain::SmartMapTools::setValue(dst, entry.first, (const drain::Castable &) entry.second);
	}
}


template <class M,class S,bool STRICT=true>
void setCastableValues(M & dst, const std::map<std::string,S> & srcMap) {
	std::cerr << __FUNCTION__ << ':' << typeid(M).name() << " <= map<str," << typeid(S).name() << ">\n";
	for (const typename std::map<std::string,S>::value_type & entry: srcMap){
		drain::SmartMapTools::setValue<M,drain::Castable,STRICT>(dst, entry.first, (const drain::Castable &) entry.second);
	}
}

template <class M>
void test(const M & m, const std::string & expectation){

	static
	const drain::SprinterLayout & jsl = drain::Sprinter::jsonLayout;

	std::cout << "Map type: " << drain::TypeName<M>::str() << '\n';
	const std::string result = drain::sprinter(m, jsl).str();
	std::cout << result << " ?= " << expectation << '\n';
	assert(result == expectation);
	std::cout << "[OK] " << '\n';

}

void run_tests(){

	const drain::SprinterLayout & jsl = drain::Sprinter::jsonLayout;

	std::map<std::string, int> eka = {{"a", 1}, {"b", 2}, {"c", 3}};
	DRAIN_TEST("std::map to JSON", expectEqual, drain::sprinter(eka, jsl).str(), "{\"a\":1,\"b\":2,\"c\":3}");

	std::map<std::string, int> toka = {{"d", 4}, {"e", 5}};
	drain::SmartMapTools::setValue(eka, "b", 22);
	DRAIN_TEST("setValue: existing key", expectEqual, eka["b"], 22);
	drain::MapTools::setValues(eka, toka);
	DRAIN_TEST("MapTools::setValues: new keys added", expectEqual, drain::sprinter(eka, jsl).str(), "{\"a\":1,\"b\":22,\"c\":3,\"d\":4,\"e\":5}");

	drain::VariableMap vmap0;
	vmap0["empty"];
	vmap0["test"] = "kolme";
	vmap0["other"] = 123;
	vmap0["boolean"] = false;
	DRAIN_TEST("VariableMap: size", expectEqual, vmap0.size(), 4);

	drain::MapTools::setValues(vmap0, eka);
	DRAIN_TEST("setValues(map): size", expectEqual, vmap0.size(), 9);
	DRAIN_TEST("setValues(map): value", expectEqual, (int)vmap0["b"], 22);

	drain::MapTools::setValues(vmap0, std::string("c=33,f=666"));
	DRAIN_TEST("setValues(string): existing", expectEqual, (int)vmap0["c"], 33);
	DRAIN_TEST("setValues(string): new", expectEqual, (int)vmap0["f"], 666);
	DRAIN_TEST("setValues(string): size", expectEqual, vmap0.size(), 10);

	drain::MapTools::setValues(vmap0, std::list<std::string>({"a","b"}), {2.34, 567.8});
	// The existing entries are of type int, hence truncated
	DRAIN_TEST("setValues(keys, values): first", expectEqual, vmap0["a"].toStr(), "2");
	DRAIN_TEST("setValues(keys, values): second", expectEqual, vmap0["b"].toStr(), "567");

	// Copying values between map types
	drain::VariableMap vmap1;
	drain::FlexVariableMap fmap;
	int iflex = 123;
	fmap["eka"].link(iflex);
	drain::SmartMapTools::setValue(vmap1, "flex2", (const drain::Castable &)fmap["eka"]);
	DRAIN_TEST("setValue(Castable): value", expectEqual, (int)vmap1["flex2"], 123);
	drain::SmartMapTools::setCastableValues(vmap1, fmap);
	DRAIN_TEST("setCastableValues: value", expectEqual, (int)vmap1["eka"], 123);
	iflex = 5;
	DRAIN_TEST("Copy is not linked", expectEqual, (int)vmap1["eka"], 123);

	// Variable maps, with separator
	int i = 123;
	float f = 0.456789;
	std::string s = "Hello, world!";
	std::vector<float> v = {1.23, 4.56, 6.78};
	drain::VariableMap vmap(',');
	vmap["i"] = i;
	vmap["f"] = f;
	vmap["v"] = v;
	vmap["s"] = s;
	DRAIN_TEST("vmap: array", expectEqual, vmap["v"].toStr(), "1.23,4.56,6.78");
	drain::Variable & vf = vmap["v"];
	vf.setSeparator(':');
	vf.setSize(2);
	DRAIN_TEST("setSize shrinks", expectEqual, vf.getElementCount(), 2);
	vf << f << f*2.0 << f*3.0;
	// The original comment said "grows from 2 to 3 elements", but the three appended values are added to the two: 5
	DRAIN_TEST("append grows", expectEqual, vf.getElementCount(), 5);

	// Reference maps
	drain::ReferenceMap rmap(',');
	rmap.link("i", i);
	rmap.link("f", f);
	rmap.link("s", s);
	DRAIN_TEST("rmap: hasKey", expectTrue, rmap.hasKey("i"));
	DRAIN_TEST("rmap: no key", expectFalse, rmap.hasKey("x"));
	DRAIN_TEST("rmap: get int", expectEqual, rmap.get("i", 0), 123);
	DRAIN_TEST("rmap: get default", expectEqual, rmap.get("x", 7), 7);
	rmap.setValues("s=Test,i=5,f=0.5");
	DRAIN_TEST("rmap: setValues(string) i", expectEqual, i, 5);
	DRAIN_TEST("rmap: setValues(string) f", expectEqual, f, 0.5f);
	DRAIN_TEST("rmap: setValues(string) s", expectEqual, s, "Test");
	rmap.setValues("2,0.25,New"); // in the order of linking: i, f, s
	DRAIN_TEST("rmap: positional s", expectEqual, s, "New");
	DRAIN_TEST("rmap: positional i", expectEqual, i, 2);
	DRAIN_TEST("rmap: positional f", expectEqual, f, 0.25f);
	{
		bool thrown = false;
		try {
			rmap.setValues("nonexistent=1");
		}
		catch (const std::exception &e){
			thrown = true;
		}
		DRAIN_TEST("rmap: unknown key rejected (strict)", expectTrue, thrown);
	}
	vmap.updateValues("i=9");
	DRAIN_TEST("vmap: updateValues existing", expectEqual, (int)vmap["i"], 9);
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	const drain::SprinterLayout & jsl = drain::Sprinter::jsonLayout;

	std::map<std::string, int> eka = {{"a", 1}, {"b", 2}, {"c", 3}};
	std::cout << drain::sprinter(eka, jsl) << '\n';
	// assert(drain::sprinter(eka, jsl).str() == "mika" );
	test(eka, "{\"a\":1,\"b\":2,\"c\":3}");

	std::map<std::string, int> toka = {{"d", 4}, {"e", 5}};
	std::cout << drain::sprinter(toka) << '\n';


	drain::SmartMapTools::setValue(eka, "b", 22);
	// drain::SmartMapTools::setValues(eka, toka);
	drain::MapTools::setValues(eka, toka);

	// SmartMapTools::setValues(eka, std::string("c=33")); NO GO, will call setValue(eka, "c", "33");
	//SmartMapTools::setValue(eka, "b", 0.2); //std::string("c=33"));
	std::cout << drain::sprinter(eka) << '\n';

	drain::VariableMap vmap0;
	vmap0["empty"];
	vmap0["test"] = "kolme";
	vmap0["other"] = 123;
	vmap0["boolean"] = false;

	drain::MapTools::setValues(vmap0, eka);
	std::cout << vmap0 << '/' << vmap0.size() << '\n';
	drain::MapTools::setValues(vmap0, std::string("c=33,f=666"));
	std::cout << "\"...\"  " << drain::sprinter(vmap0.getKeyList()) << '|' << vmap0 << '/' << vmap0.size() << '\n';
	//SmartMapTools::updateValues(vmap0, std::string("g=7,h=8"));
	drain::MapTools::setValues(vmap0, vmap0.getKeyList(), {2.34, 567.8});
	std::cout << "{...}  " << drain::sprinter(vmap0.getKeyList()) << '|' << vmap0 << '/' << vmap0.size() << '\n';
	drain::MapTools::setValues(vmap0, {"111", "222", "333"});
	std::cout << "{...}  " << vmap0 << '/' << vmap0.size() << '\n';

	drain::VariableMap vmap1;
	drain::FlexVariableMap fmap;
	int iflex = 123;
	fmap["eka"].link(iflex);
	//
	// setValue<M,S,STRICT>(dst, entry.first, (const drain::Castable &) entry.second);
	drain::SmartMapTools::setValue(vmap1, "flex2", (const drain::Castable &)fmap["eka"]);
	/*
	for (const drain::FlexVariableMap::value_type & entry: fmap){
		drain::SmartMapTools::setValue(vmap1, entry.first, (const drain::Castable &) entry.second);
	}
	*/
	/*
	const std::map<std::string,drain::FlexVariable> & refmap = fmap;
	for (const std::map<std::string,drain::FlexVariable>::value_type & entry: refmap){
		drain::SmartMapTools::setValue(vmap1, entry.first, (const drain::Castable &) entry.second);
	}
	*/

	drain::SmartMapTools::setCastableValues(vmap1, fmap);
	// setCastableValues2(vmap1, refmap);
	//vmap1.importCastableMap(vmap0);
	//vmap1.importCastableMap(fv);
	// vmap1["flex1"] = (const drain::Castable &)fv;
	//
	std::cout << "vmap1: " << vmap1 << '\n';

	if (argc < 2){
		std::cout << "SmartMap demo\n";
		std::cout << "Creates entries: int i, float f and string s. Assign these on the command line.\n";
		//std::cout << "See also: SmartMap-example\n";
		std::cout << "Example: " << argv[0] << " 123,0.25,hello s=hello i=5.67,hello x=1,s=test\n";
		return 1;
	}



	/*
	drain::Variable test(typeid(float));
	test = 123.456;
	std::cout << "test=" << test << ',' << test.getElementCount() <<  '\n';
	test.toJSON(std::cout);
	 */

	//exit(0);

	/// Initial values
	int i = 123;
	float f = 0.456789;
	std::string s = "Hello, world!";
	std::vector<float> v = {1.23, 4.56, 6.78};

	/* SmartMap is not this smart...
	drain::SmartMap<std::string> smap;
	smap["i"] = i;
	smap["f"] = f;
	smap["s"] = s;
	smap["v"] = v;
	*/

	drain::VariableMap vmap(',');
	vmap["i"] = i;
	drain::Variable & rf = vmap["f"] = f;
	std::cout << "f=" << rf << '#'<< rf.getElementCount() <<  '\n';
	vmap["v"] = v;

	vmap["s"] = s;
	std::cout << '\t'  << vmap <<  '\n';
	drain::Variable & vf = vmap["v"];
	vf.setSeparator(':');
	vf.setSize(2);
	vf << f << f*2.0 << f*3.0;  // grows from 2 to 3 elements
	//vmap.toJSON(std::cout);
	info(vmap);
	std::cout << '\n';


	drain::ReferenceMap rmap(',');
	rmap.link("i", i);
	rmap.link("f", f);
	rmap.link("s", s);
	// rmap.link("V", v);
	//rmap.toJSON(std::cout);
	//info(rmap);
	//std::cout << '\n';

	//rmap["V"] = vf;
	//rmap["V"] = (const drain::Castable &) vf;
	// rmap["V"] = vf;
	//rmap.toJSON(std::cout);
	info(rmap);
	std::cout << '\n';

	// drain::Castable c;

	for (int i=1; i<argc; ++i){

		const char *s = argv[i];

		std::cout << "Input:" << s << '\n';

		if (rmap.hasKey(s)){
			std::cout << "-int\t"    << rmap.get(s, 0)   << std::endl;
			std::cout << "-float\t"  << rmap.get(s, 0.0) << std::endl;
			std::cout << "-string\t" << rmap.get(s, "<?>") << std::endl;
			continue;
		}

		std::cout << "Updating  values\n";

		try {
			std::cout << "-VarMap: ";
			vmap.updateValues(s);
			std::cout << '\t'  << vmap <<  '\n';
			std::cout << "-RefMap: ";
			rmap.updateValues(s);
			std::cout << '\t'  << rmap <<  '\n';

		} catch (std::runtime_error & e) {
			std::cout << " e.what(): " << e.what() << std::endl;
		}

		std::cout << '\n';

		std::cout << "Setting values" << '\n';  // << s

		try {
			std::cout << "- VarMap: ";
			//vmapOrd.setValues(s);
			//std::cout << "ord\t"  << vmapOrd <<  '\n';
			vmap.setValues(s);
			std::cout << vmap <<  '\n';
			//vmap.toJSON(std::cout);
			std::cout << '\n';

		} catch (std::runtime_error & e) {
			std::cout << " e.what(): " << e.what() << std::endl;
		}

		try {
			std::cout << "- RefMap: ";
			//rmapOrd.setValues(s);
			//std::cout << "ord\t"  << rmapOrd <<  '\n';
			rmap.setValues(s);
			std::cout << rmap <<  '\n';
			//rmap.toJSON(std::cout);
			std::cout << '\n';
		} catch (std::runtime_error & e) {
			std::cout << " e.what(): " << e.what() << std::endl;
		}

		std::cout << '\n';

		// std::cout << "Now strictly: \n\n";
		// r.strict = true;
		// v.strict = true;
	}

	//std::cout << "finally" << r << std::endl;
	/*
	drain::ReferenceMap rmap2;
	std::vector<char> memory; // todo typedef
	rmap.serialize(vmap, & memory);
	*/

	return 0;
}
