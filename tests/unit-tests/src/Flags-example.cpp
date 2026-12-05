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
// RegExp,
REQUIRE:    drain/{Log,Sprinter,StringTools,TextStyleVT100}.cpp
REQUIRE:    drain/util/FlagBase.cpp
RE QUIRE:    drain/image/AlignSVG.cpp

pikamake.sh drain/examples/Flags-example.cpp

 */

#include <stdlib.h>

#include <iostream>
#include <limits>
#include <list>
#include <map>
#include <sstream>
#include <set>
#include <typeinfo>
#include <vector>

#include <drain/StringTools.h>
#include <drain/TypeUtils.h>
// #include <drain/Dictionary.h>
#include <drain/util/EnumFlagger.h>
#include <drain/util/Test.h>


#include <cassert>



template <typename T>
void setValue(T & flagger, const std::string & arg){

	try {

		std::cout << drain::TypeName<T>::str() << ", dict=" << flagger.getDict() << '\n';
		// std::cout << "test...\n";
		if (arg.empty()){
			std::cout << " empty assign, current=" << flagger.value << '\n';
		}
		else {
			flagger.set(arg);
			std::cout << flagger << " = (" << flagger.value << ')'; // << '\n';
		}
	}
	catch (const std::exception &e) {
		// std::cout << " --> error: " << e.what() << '\n';
	}
	std::cout << '\n';

}

/*
enum Mode {DATA, SPACE, TIME};
template <>
const drain::Enum<Mode>::dict_t  drain::Enum<Mode>::dict = {
		{"DATA", DATA},
		{"ELANGLE", SPACE},
		{"TIME", TIME},
};
*/



enum Role {NONE=0, USER=1, GROUP=2, OTHER=4, ALL=USER|GROUP|OTHER};

DRAIN_ENUM_DICT(Role) = {
		DRAIN_ENUM_ENTRY(Role, NONE),
		DRAIN_ENUM_ENTRY(Role, USER),
		DRAIN_ENUM_ENTRY(Role, GROUP),
		DRAIN_ENUM_ENTRY(Role, OTHER),
		DRAIN_ENUM_ENTRY(Role, ALL),
};

DRAIN_ENUM_OSTREAM(Role);


typedef drain::EnumFlagger<drain::SingleFlagger<Role> > RoleFlagger;
typedef drain::EnumFlagger<drain::MultiFlagger<Role> >  MultiRoleFlagger;

struct Mode {
	static const int DATA;
	static const int SPACE;
	static const int TIME;
};
const int Mode::DATA  = 1;
const int Mode::SPACE = 2;
const int Mode::TIME  = 5;


typedef drain::SingleFlagger<int> ModeFlagger;
typedef drain::MultiFlagger<int>  MultiModeFlagger;

/** The dict could be declared with DRAIN_ENUM_DICT2, with OWNER=Mode template parameter.
 *  But it would be const, and we want to modify the dict below.
 */
// DRAIN_ENUM_DICT2(int, Mode) =
// non-const!
drain::Enum<int,Mode>::dict_t modeDict =
{
		DRAIN_ENUM_ENTRY(Mode, DATA),
		DRAIN_ENUM_ENTRY(Mode, SPACE),
		DRAIN_ENUM_ENTRY(Mode, TIME),
};


template <typename T>
void modifyDict(drain::Dictionary<std::string,T> & dict, const std::string & key, const T& value){
	try {
	  dict.add(key, value);
	}
	catch (const std::exception &e) {
		std::cout << " --> error: " << e.what() << '\n';
	}
}

namespace drain {

DRAIN_TYPENAME(Role);
DRAIN_TYPENAME(Mode);

DRAIN_TYPENAME(RoleFlagger);
DRAIN_TYPENAME(MultiRoleFlagger);
DRAIN_TYPENAME(ModeFlagger);
DRAIN_TYPENAME(MultiModeFlagger);

}


void test_exceptions(){

	unsigned short i = 0;

	while (true){
		try {
			switch (i){
			case 0:
				// Do something bad!
				break;
			default:
				return;
			}
		}
		catch (const std::exception & e) {

			continue;
		}

	}
}


// #define DRAIN_CHECK(expectEqual, multiRole.str(), "NONE");
// #define DRAIN_CHECK(func, value, reference) { std::cerr << #value << " == " << #reference << "?\n"; drain::Test::func(value, reference); }

/**
 *  Works for SingleFlagger and MultiFlagger
 *  (Does not call add().
 */
// template <typename T>
// void test_flagger(){

// template <typename E,typename V>
// void test_flagger(drain::FlaggerBase<E,V> & flagger){

template <typename T>
void test_enum_flagger(){

	using namespace drain;
	Logger mout(__FILE__, __FUNCTION__);


	//typedef drain::FlaggerBase<E,V> flagger_t;
	//typedef V value_t;
	typedef T flagger_t;
	typedef typename T::value_t value_t;
	typedef typename T::storage_t storage_t;

	mout.note("Cross checking keys and states of ENUM : ", drain::TypeName<flagger_t>::str());

	flagger_t flagger;


	//const value_t ZERO = static_cast<value_t>(0);
	const storage_t ZERO = static_cast<storage_t>(0);
	DRAIN_TEST("Initial state ~ zero:  ", expectEqual, ZERO, flagger);
	DRAIN_TEST("Initial state ~ empty str:  ", expectEqual, flagger.str(), "");

	const typename flagger_t::dict_t & dict = flagger.getDict();

	//for (const auto & r: {Role::NONE, Role::USER, Role::GROUP, Role::ALL}){
	for (const auto & entry: dict){
		mout.note("...cross-check ", entry.first, " - ", entry.second);
		const value_t & key = entry.second;
		mout.info("...keys (enum/int) ", key);
		Test::expectEqual(flagger_t(key), key);
		mout.info("...as strings ", key);
		//if (static_cast<storage_t>(key) == 0){
		if (static_cast<int>(key) == 0){
			Test::expectEqual(flagger_t(key).str(), "");
		}
		else {
			Test::expectEqual(flagger_t(key).str(), dict.getKey(key));
		}
		//std::cerr << __FUNCTION__ << ' ' << drain::TypeName<RoleFlagger>::str() << '\n';
		mout.info("...set it ", key);
		flagger.set(key);
		Test::expectEqual(flagger, key);
		std::cerr << '\n';
	}


}


template <typename T>
void test_flagger(T & flagger){

	using namespace drain;
	Logger mout(__FILE__, __FUNCTION__);

	typedef T flagger_t;
	typedef typename T::value_t     value_t;
	//typedef typename T::storage_t storage_t;

	mout.note("Cross checking keys and states of: ", drain::TypeName<flagger_t>::str());

	// const value_t ZERO = static_cast<value_t>(0);
	flagger.reset();
	DRAIN_TEST("Initial state ~ false: ", expectFalse, flagger);
	// mout.note("Cross check keys and flagger states");
	// TODO: template

	const typename flagger_t::dict_t & dict = flagger.getDict();

	//for (const auto & r: {Role::NONE, Role::USER, Role::GROUP, Role::ALL}){
	for (const auto & entry: dict){
		mout.note("...cross-check ", entry.first, " - ", entry.second);
		const value_t & key = entry.second;
		mout.info("...assign ", key);
		flagger.set(key);
		Test::expectTrue(flagger.isSet(key));
		//Test::expectEqual(flagger, key);
		// std::cerr << __FUNCTION__ << ' ' << drain::TypeName<RoleFlagger>::str() << '\n';
		std::cerr << '\n';
	}


}


/// Returns true, if the function raises an error (Logger throws std::runtime_error when verbosity is above LOG_ERR).
template <typename F>
bool raisesError(F func){
	try {
		func();
	}
	catch (const std::runtime_error & e) {
		return true;
	}
	return false;
}


/// Assigning flags using keys and numeric strings, like in command line arguments.
void test_string_assignment(){

	using namespace drain;

	// Single-valued: exactly one key (or its numeric value)
	{
		RoleFlagger role;

		role.set(std::string("GROUP"));
		DRAIN_TEST("Single: key", expectEqual, role.getValue(), Role::GROUP);
		DRAIN_CHECK(expectEqual, role.str(), "GROUP");

		role.set(std::string("4"));
		DRAIN_TEST("Single: numeric string", expectEqual, role.getValue(), Role::OTHER);
		DRAIN_CHECK(expectEqual, role.str(), "OTHER");

		role.set(std::string(""));
		DRAIN_TEST("Single: empty string leaves value intact", expectEqual, role.getValue(), Role::OTHER);

		DRAIN_TEST("Single: combination of keys is an error", expectTrue, raisesError([&](){ role.set(std::string("USER,GROUP")); }));
		DRAIN_TEST("Single: number not in dict is an error",  expectTrue, raisesError([&](){ role.set(std::string("3")); }));
	}

	// Multi-valued: keys and numbers combined with bitwise OR
	{
		MultiRoleFlagger role;

		role.set(std::string("USER,GROUP"));
		DRAIN_TEST("Multi: two keys", expectEqual, role.getValue(), 3);
		DRAIN_CHECK(expectEqual, role.str(), "USER,GROUP");

		role.set(std::string("3"));
		DRAIN_TEST("Multi: numeric string", expectEqual, role.getValue(), 3);

		role.set(std::string("USER,4"));
		DRAIN_TEST("Multi: key and number", expectEqual, role.getValue(), 5);
		DRAIN_CHECK(expectEqual, role.str(), "USER,OTHER");

		role.set(std::string("ALL"));
		DRAIN_TEST("Multi: combined key", expectEqual, role.getValue(), 7);
		DRAIN_CHECK(expectEqual, role.str(), "ALL");

		role.set(std::string(""));
		DRAIN_TEST("Multi: empty string resets", expectFalse, role);

		role.set(Role::ALL);
		role.set(std::string("0"));
		DRAIN_TEST("Multi: '0' resets", expectFalse, role);

		DRAIN_TEST("Multi: unknown key is an error", expectTrue, raisesError([&](){ role.set(std::string("FOO")); }));
		DRAIN_TEST("Multi: '|' is not a separator",  expectTrue, raisesError([&](){ role.set(std::string("USER|GROUP")); }));
	}

	// Numeric strings are accepted only as a whole, with optional surrounding spaces
	{
		RoleFlagger role;
		role.set(Role::GROUP);
		role.set(std::string(" 4 "));
		DRAIN_TEST("Single: number with spaces", expectEqual, role.getValue(), Role::OTHER);
	}

	// Failed assignments must not store a wrong state: the flagger is left unchanged.
	// First as errors are thrown (verbosity above LOG_ERR), then as they are only logged.
	const std::vector<std::string> badKeys = {"FOO", "3abc", "3", "-1", "USER,GROUP"};
	{
		RoleFlagger single;
		single.set(Role::OTHER);
		for (const std::string & key: badKeys){
			DRAIN_TEST("Single: bad key '" + key + "' raises an error", expectTrue, raisesError([&](){ single.set(key); }));
			DRAIN_TEST("Single: bad key '" + key + "' leaves value", expectEqual, single.getValue(), Role::OTHER);
		}

		MultiRoleFlagger multi;
		multi.set(Role::USER, Role::OTHER);
		for (const std::string & key: {"USER,FOO", "3abc", "-1", "USER,3abc"}){
			DRAIN_TEST("Multi: bad key '" + key + "' raises an error", expectTrue, raisesError([&](){ multi.set(key); }));
			DRAIN_TEST("Multi: bad key '" + key + "' leaves value", expectEqual, multi.getValue(), 5);
		}
	}

	{
		const int verbosity = drain::getLog().getVerbosity();
		drain::getLog().setVerbosity(LOG_ERR);  // errors are only logged

		RoleFlagger single;
		single.set(Role::OTHER);
		for (const std::string & key: badKeys){
			single.set(key);
			DRAIN_TEST("Single, not throwing: bad key '" + key + "' leaves value", expectEqual, single.getValue(), Role::OTHER);
		}

		// Invalid parts of a multi-key string contribute nothing, in particular "3abc" is not taken as 3.
		MultiRoleFlagger multi;
		multi.set(std::string("3abc"));
		DRAIN_TEST("Multi, not throwing: '3abc' is not 3", expectEqual, multi.getValue(), 0);
		multi.set(std::string("USER,3abc"));
		DRAIN_TEST("Multi, not throwing: valid part kept", expectEqual, multi.getValue(), Role::USER);
		multi.set(std::string("-1"));
		DRAIN_TEST("Multi, not throwing: '-1' is not all bits", expectEqual, multi.getValue(), 0);

		drain::getLog().setVerbosity(verbosity);
	}

	// String literals, not only std::string
	{
		MultiRoleFlagger role;

		role.set("USER,GROUP");
		DRAIN_TEST("Multi literal: set", expectEqual, role.getValue(), 3);

		role.add("OTHER");
		DRAIN_TEST("Multi literal: add", expectEqual, role.getValue(), 7);

		role.set("USER", "OTHER");
		DRAIN_TEST("Multi literal: several keys", expectEqual, role.getValue(), 5);

		role.set("USER", Role::GROUP);
		DRAIN_TEST("Multi literal: key and enum value", expectEqual, role.getValue(), 3);

		MultiRoleFlagger constructed("GROUP,OTHER");
		DRAIN_TEST("Multi literal: constructor", expectEqual, constructed.getValue(), 6);

		RoleFlagger single;
		single.set("GROUP");
		DRAIN_TEST("Single literal: set", expectEqual, single.getValue(), Role::GROUP);
	}

	// Checking by key
	{
		MultiRoleFlagger multi;
		multi.set(Role::USER, Role::OTHER);
		DRAIN_TEST("Multi: isSet(key), set",   expectTrue,  multi.isSet("USER"));
		DRAIN_TEST("Multi: isSet(key), unset", expectFalse, multi.isSet("GROUP"));
		DRAIN_TEST("Multi: isSet(key), combined key not fully set", expectFalse, multi.isSet("ALL"));

		RoleFlagger single;
		single.set(Role::GROUP);
		DRAIN_TEST("Single: isSet(key), set",   expectTrue,  single.isSet("GROUP"));
		DRAIN_TEST("Single: isSet(key), unset", expectFalse, single.isSet("USER"));
	}

}


/// A copy has a value of its own, unless the source is linked to an external variable
void test_copying(){

	using namespace drain;

	{
		MultiRoleFlagger a;
		a.set(Role::USER);

		MultiRoleFlagger b(a);
		DRAIN_TEST("Multi copy: same value", expectEqual, b.getValue(), Role::USER);

		b.set(Role::GROUP);
		DRAIN_TEST("Multi copy: source unaffected", expectEqual, a.getValue(), Role::USER);
		DRAIN_TEST("Multi copy: copy modified",     expectEqual, b.getValue(), Role::GROUP);

		a.set(Role::OTHER);
		DRAIN_TEST("Multi copy: copy unaffected by source", expectEqual, b.getValue(), Role::GROUP);
	}

	{
		RoleFlagger a;
		a.set(Role::USER);

		RoleFlagger b(a);
		b.set(Role::OTHER);
		DRAIN_TEST("Single copy: source unaffected", expectEqual, a.getValue(), Role::USER);
		DRAIN_TEST("Single copy: copy modified",     expectEqual, b.getValue(), Role::OTHER);
	}

	// The copy must not refer to the storage of a destroyed source
	{
		MultiRoleFlagger *source = new MultiRoleFlagger;
		source->set(Role::ALL);
		MultiRoleFlagger copy(*source);
		delete source;
		DRAIN_TEST("Copy outlives the source", expectEqual, copy.getValue(), Role::ALL);
		copy.set(Role::USER);
		DRAIN_TEST("Copy outlives the source, modified", expectEqual, copy.getValue(), Role::USER);
	}

	// Linked flagger: the copy remains linked to the same external variable
	{
		std::size_t bits = 0;
		MultiModeFlagger linked(modeDict, bits);
		MultiModeFlagger copy(linked);

		copy.set(std::string("SPACE"));
		DRAIN_TEST("Linked copy: writes to the same variable", expectEqual, bits, 2);
		DRAIN_TEST("Linked copy: source sees the change", expectEqual, linked.str(), "SPACE");
	}

}


/// Bit manipulation and string presentation of multi-valued flaggers
void test_multiflagger_bits(){

	using namespace drain;

	MultiRoleFlagger role;

	role.set(Role::ALL);
	role.unset(Role::GROUP);
	DRAIN_TEST("Unset one bit", expectEqual, role.getValue(), 5);
	DRAIN_CHECK(expectEqual, role.str(), "USER,OTHER");
	DRAIN_CHECK(expectFalse, role.isSet(Role::ALL));
	DRAIN_CHECK(expectTrue,  role.isSet(Role::USER));

	role.set(Role::USER);
	DRAIN_TEST("Zero bits are always set", expectTrue, role.isSet(Role::NONE));

	role.set(Role::USER, Role::OTHER);
	std::stringstream sstr;
	sstr << role;
	DRAIN_TEST("Output stream", expectEqual, sstr.str(), "USER,OTHER");

	role.set(Role::USER, Role::GROUP, Role::OTHER);
	DRAIN_TEST("An exact match is preferred over a list of keys", expectEqual, role.str(), "ALL");

	role.reset();
	DRAIN_TEST("Reset: false", expectFalse, role);
	DRAIN_TEST("Reset: empty string", expectEqual, role.str(), "");
}


/// Flaggers of integer type, with overlapping values: Mode::TIME (5) contains the bit of Mode::DATA (1).
void test_int_flaggers(){

	using namespace drain;

	{
		ModeFlagger mode(modeDict);

		mode.set(std::string("TIME"));
		DRAIN_TEST("Int single: key", expectEqual, mode.getValue(), Mode::TIME);
		DRAIN_CHECK(expectEqual, mode.str(), "TIME");

		mode.set(std::string("2"));
		DRAIN_TEST("Int single: numeric string", expectEqual, mode.getValue(), Mode::SPACE);
		DRAIN_CHECK(expectEqual, mode.str(), "SPACE");

		DRAIN_TEST("Int single: number not in dict is an error", expectTrue, raisesError([&](){ mode.set(std::string("3")); }));
	}

	{
		MultiModeFlagger mode(modeDict);

		mode.set(std::string("DATA,SPACE"));
		DRAIN_TEST("Int multi: two keys", expectEqual, mode.getValue(), 3);
		DRAIN_CHECK(expectEqual, mode.str(), "DATA,SPACE");

		mode.set(std::string("TIME"));
		DRAIN_TEST("Int multi: overlapping value, exact match", expectEqual, mode.str(), "TIME");

		mode.set(std::string("DATA,SPACE,TIME"));
		DRAIN_TEST("Int multi: all three", expectEqual, mode.getValue(), 7);
		DRAIN_CHECK(expectEqual, mode.str(), "DATA,SPACE,TIME");

		mode.set(Mode::DATA, Mode::SPACE);
		DRAIN_TEST("Int multi: overlapping value not covered", expectFalse, mode.isSet(Mode::TIME));
		DRAIN_TEST("Int multi: partial value covered", expectTrue, mode.isSet(Mode::DATA));
	}

	// A flagger can be linked to an external variable
	{
		std::size_t bits = 0;
		MultiModeFlagger mode(modeDict, bits);

		mode.set(std::string("DATA,SPACE"));
		DRAIN_TEST("Linked: writes to external variable", expectEqual, bits, 3);

		bits = 2;
		DRAIN_TEST("Linked: reads external variable", expectEqual, mode.str(), "SPACE");
	}

}


/// Static utilities for dictionaries of bit flags
void test_flag_resolver(){

	using namespace drain;

	FlagResolver::dict_t dict;

	DRAIN_TEST("addEntry: first free bit",  expectEqual, FlagResolver::addEntry(dict, "A"), 1);
	DRAIN_TEST("addEntry: second free bit", expectEqual, FlagResolver::addEntry(dict, "B"), 2);
	DRAIN_TEST("addEntry: third free bit",  expectEqual, FlagResolver::addEntry(dict, "C"), 4);
	DRAIN_TEST("addEntry: existing key keeps its value", expectEqual, FlagResolver::addEntry(dict, "A"), 1);
	DRAIN_TEST("addEntry: explicit value", expectEqual, FlagResolver::addEntry(dict, "G", 64), 64);
	DRAIN_TEST("addEntry: free bit skips used ones", expectEqual, FlagResolver::addEntry(dict, "D"), 8);
	DRAIN_TEST("getFreeBit", expectEqual, FlagResolver::getFreeBit(dict), 16);

	DRAIN_TEST("getIntValue: keys",         expectEqual, FlagResolver::getIntValue(dict, "A,C"), 5);
	DRAIN_TEST("getIntValue: key and number", expectEqual, FlagResolver::getIntValue(dict, "A,8"), 9);
	DRAIN_TEST("getIntValue: empty",        expectEqual, FlagResolver::getIntValue(dict, ""), 0);
	DRAIN_TEST("getIntValue: unknown key is an error", expectTrue, raisesError([&](){ FlagResolver::getIntValue(dict, "X"); }));

	DRAIN_TEST("getKeys: default separator", expectEqual, FlagResolver::getKeys(dict, 5), "A,C");
	DRAIN_TEST("getKeys: custom separator",  expectEqual, FlagResolver::getKeys(dict, 5, '|'), "A|C");
	DRAIN_TEST("getKeys: no bits",           expectEqual, FlagResolver::getKeys(dict, 0), "");

	std::list<int> values;
	FlagResolver::valuesToList(5, dict, values);
	DRAIN_TEST("valuesToList: count", expectEqual, values.size(), 2);
	DRAIN_TEST("valuesToList: first", expectEqual, values.front(), 1);
	DRAIN_TEST("valuesToList: last",  expectEqual, values.back(), 4);
}


void run_tests(){

	using namespace drain;

	Logger  mout(__FILE__, __FUNCTION__);

	mout.info("Test enum type: ", TypeName<Role>::str());

	DRAIN_TEST("An empty key should correspond to zero: ", expectEqual,      0, Role::NONE);
	DRAIN_TEST("An empty key should correspond to false: ", expectEqual, false, Role::NONE);
	DRAIN_TEST("Should be non-zero: ", expectNotEqual,     0, Role::GROUP);
	DRAIN_TEST("Should be non-zero: ", expectNotEqual, false, Role::GROUP);

	// mout.info("Test single-valued Flagger: ", TypeName<RoleFlagger>::str());
	/** Note: was initialized with std macro:
	 *  DRAIN_ENUM_ENTRY(Role, NONE)
	 *  so string is "NONE", not "" for example.
	 */

	mout.note("Testing flagger (enum, simple): ", TypeName<RoleFlagger>::str());

	/*
	DRAIN_TEST("Initial state should be empty: ", expectEqual, RoleFlagger(),  Role::NONE);
	DRAIN_TEST("Initial state should be empty: ", expectEqual, RoleFlagger().str(), "");
	*/
	//DRAIN_TEST("Initial state ~ empty str:  ", expectEqual, flagger, "");

	//test_flagger<RoleFlagger>();

	RoleFlagger role;
	test_flagger(role);
	test_enum_flagger<RoleFlagger>();

	// std::cout << __FUNCTION__ << ' ' << drain::TypeName<RoleFlagger>::str() << '\n';
	// role.set("");
	role.reset();
	DRAIN_TEST("After reset", expectFalse, role);
	DRAIN_TEST("After reset", expectEqual, role, Role::NONE);
	DRAIN_TEST("After reset", expectFalse, role.isSet(Role::USER));

	role.set(Role::ALL);
	DRAIN_CHECK(expectTrue, role);
	DRAIN_CHECK(expectFalse, role.isSet(Role::USER));
	DRAIN_CHECK(expectFalse, role.isSet(Role::GROUP));
	DRAIN_CHECK(expectFalse, role.isSet(Role::OTHER));


	mout.note("Testing flagger (enum, multiple): ", TypeName<MultiRoleFlagger>::str());

	//RoleFlagger()::str();
	mout.note("Enum empties: (single, multiple): ", RoleFlagger().str(), ',', MultiRoleFlagger().str());

	MultiRoleFlagger multiRole;
	test_flagger(multiRole);
	test_enum_flagger<MultiRoleFlagger>();
	/*
	DRAIN_CHECK(expectEqual, multiRole, NONE);
	DRAIN_CHECK(expectEqual, multiRole.str(), "");
	DRAIN_CHECK(expectFalse, multiRole);
	*/

	multiRole.set(Role::USER);
	DRAIN_CHECK(expectEqual,    multiRole, Role::USER);
	DRAIN_CHECK(expectNotEqual, multiRole, Role::GROUP);
	DRAIN_CHECK(expectTrue, multiRole.isSet(Role::USER));
	//DRAIN_CHECK(expectTrue, multiRole.isAnySet(Role::USER, Role::GROUP));

	/*
	multiRole.reset();
	DRAIN_CHECK(expectEqual, multiRole, NONE);
	DRAIN_CHECK(expectEqual, multiRole.str(), "");
	DRAIN_CHECK(expectFalse, multiRole);
	*/

	// assert(multiRole.str() == "");
	// multiRole.set(Role::GROUP);
	multiRole = Role::ALL;
	DRAIN_CHECK(expectTrue, multiRole.isSet(Role::ALL));
	DRAIN_CHECK(expectTrue, multiRole.isSet(Role::GROUP));
	DRAIN_CHECK(expectTrue, multiRole.isAnySet(Role::GROUP, Role::OTHER));
	DRAIN_CHECK(expectEqual, multiRole, Role::ALL);
	DRAIN_CHECK(expectNotEqual, multiRole, Role::GROUP);
	DRAIN_CHECK(expectNotEqual, multiRole, Role::USER);

	DRAIN_TEST("Somewhat complex string...", expectEqual, multiRole.str(), "ALL"); // "USER,GROUP,OTHER,ALL");
	// std::cout << __FUNCTION__ << ' ' << multiRole << '\n';

	multiRole.set(Role::USER, Role::GROUP);
	DRAIN_CHECK(expectEqual, multiRole.str(), "USER,GROUP");

	multiRole.set(Role::USER);
	DRAIN_CHECK(expectEqual,    multiRole, Role::USER);
	DRAIN_CHECK(expectNotEqual, multiRole, Role::GROUP);

	multiRole.add(Role::OTHER);
	DRAIN_CHECK(expectTrue, multiRole.isSet( Role::USER));
	DRAIN_CHECK(expectTrue, multiRole.isSet( Role::OTHER));
	DRAIN_CHECK(expectFalse,multiRole.isSet( Role::GROUP));
	DRAIN_CHECK(expectFalse,multiRole.isSet( Role::ALL));

	DRAIN_CHECK(expectTrue, multiRole.isAnySet( Role::OTHER));
	DRAIN_CHECK(expectFalse,multiRole.isAnySet( Role::GROUP, Role::ALL));


	mout.note("Testing flagger (int, simple): ", TypeName<ModeFlagger>::str());
	ModeFlagger modeFlagger(modeDict);
	test_flagger(modeFlagger);

	mout.note("Testing flagger (int, multiple): ", TypeName<MultiModeFlagger>::str());
	MultiModeFlagger multiModeFlagger(modeDict);
	test_flagger(multiModeFlagger);

	mout.note("Testing assignment by strings");
	test_string_assignment();

	mout.note("Testing bits of multi-flaggers");
	test_multiflagger_bits();

	mout.note("Testing flaggers of integer type");
	test_int_flaggers();

	mout.note("Testing FlagResolver");
	test_flag_resolver();

	mout.note("Testing copying of flaggers");
	test_copying();

}

int main(int argc, char **argv){

	drain::getLog().setVerbosity(LOG_INFO);

	/// Set 1: Flaggers using enum type \c Role .
	RoleFlagger           roleFlagger;
	MultiRoleFlagger multiRoleFlagger;

	ModeFlagger           modeFlagger(modeDict); // ({{"DATA", Mode::DATA}, {"SPACE", Mode::SPACE}, {"TIME", Mode::TIME}});
	MultiModeFlagger multiModeFlagger(modeDict); // ({{"DATA", Mode::DATA}, {"SPACE", Mode::SPACE}, {"TIME", Mode::TIME}});



	if (argc == 1){

		std::cerr << "Define flags as (key,value) pairs and then assign flags. \n";
		std::cerr << "A flag is a bit or several bits in binary vectors, ie. unsigned integers.\n";
		std::cerr << "This demo imitates setting and resetting file permission flags. \n";

		std::cerr << "Usage:\n";
		std::cerr << '\t' << argv[0] << " <key>=<value> [ <key>=<value> <key>=<value> ...]  <x>,<x2>,...\n";
		std::cerr << "\t" << argv[0] << " test\n";
		// std::cerr << "Usage:\n\t" << argv[0] << " <key>=<value> [ <key>=<value> <key>=<value> ...]  <x>,<x2>,...\n";

		std::cerr << "Example: \n";
		std::cerr << '\t' << argv[0] << " WAIT=32 SLEEP=64   96  WAIT SLEEP '' 0 \n";
		std::cerr << '\t' << argv[0] << " test\n";
		//std::cerr<< flags << '\n';
		std::cerr << "Dictionaries: \n";
		std::cerr << '\t' << drain::TypeName<Role>::str() << ": " << roleFlagger.getDict() << '\n';
		std::cerr << '\t' << drain::TypeName<Mode>::str() << ": " << modeFlagger.getDict() << " (modifiable)" << '\n';
		//std::cerr << flags.getKeys(9, '|') << '\n'; //td::endl;  // "RUN|LOG"
		return 1;
	}
	else if (argc == 2){
		if (strcmp(argv[1], "test") == 0){
			run_tests();
		}
		return 0;
	}


	/*
	flags.set(13);
	std::cout<< flags << '\n';
	std::cout<< flags.getKeys(9, '|') << '\n'; //std::endl;  // "RUN|LOG"
	*/



	std::cout << '\n';

	// using namespace drain::image;

	for (int i = 1; i < argc; ++i) {

		/// Check if argument contains '='
		const std::string arg(argv[i]);

		std::cout << "Arg[" << i << "]: '" << arg << "' ---------------------" << '\n';
		std::cout << '\n';

		std::string::size_type j = arg.find('=');
		if (j < arg.size()){
			if (j == (arg.size()-1)){
				std::cerr << "assignment without value: " << arg << std::endl;
				return 1;
			}
			std::cout << "Add entry to dicts" << '\n';
			//MyFlagger::storage_t value;
			int value = 0;
			std::stringstream sstr(arg.substr(j+1));
			sstr >> value;
			modifyDict(modeDict, arg.substr(0,j), value);
			// flags.getDict().add(arg.substr(0,j), value);
			// std::cout << " -> dict: " << flags.getDict() << '\n';
			// "Test": tries to add
			//drain::FlagResolver::addEntry(accessDict, arg.substr(0,j), value);
			// accessDict.add(arg.substr(0,j), value);
			// std::cout << " -> dict: " << accessDict << '\n';
			std::cout << '\n';
		}
		else {
			/// Assign flags and display resulting keys
			setValue(roleFlagger, arg);
			std::cout << '\n';
			setValue(multiRoleFlagger, arg);
			std::cout << '\n';
			setValue(modeFlagger, arg);
			std::cout << '\n';
			setValue(multiModeFlagger, arg);
			std::cout << '\n';
		}

	}





	return 0;
}
