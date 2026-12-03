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
