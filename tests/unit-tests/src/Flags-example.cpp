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


/*
*/
/*
template <typename E, typename T>
void setValue(drain::FlaggerBase<E,T> & flagger, const std::string & arg){
*/

//DRAIN_TYPENAME_T(drain::FlaggerBase, T);

template <typename T>
void setValue(T & flagger, const std::string & arg){

	try {

		std::cout << drain::TypeName<T>::str() << '\n';

		std::cout << "Flagger<" << drain::TypeName<T>::str() << ">, dict=" << flagger.getDict() << '\n';
		// std::cout << "test...\n";
		if (arg.empty()){
			std::cout << " empty assign, current=" << flagger.value << '\n';
		}
		else {
			flagger.set(arg);
			// << " value='" << arg << "' -> "
			std::cout << flagger << " = (" << flagger.value << ')'; // << '\n';
			// std::cout << "  Resolved: '" << drain::FlagResolver::getKeys(flagger.getDict(), flagger) << "'\n";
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

// Helper macros
/*
#define ENUM_PAIR(NSPACE, ARG) {#ARG, NSPACE::ARG}
#define APPLY_ENUM_ENTRY(NSPACE, ...)  APPLY_ENUM_ENTRY_HELPER(NSPACE, __VA_ARGS__)

#define APPLY_ENUM_ENTRY_HELPER(NSPACE, FIRST, ...) \
    ENUM_PAIR(NSPACE, FIRST) IF_NOT_EMPTY(__VA_ARGS__)(, APPLY_ENUM_ENTRY(NSPACE, __VA_ARGS__))

// Helper for variadic arguments expansion
#define IF_NOT_EMPTY(...) IF_NOT_EMPTY_HELPER(__VA_ARGS__, 1, 0)
#define IF_NOT_EMPTY_HELPER(_1, _2, NON_EMPTY, ...) NON_EMPTY

// Main macro
#define enum_entry(NSPACE, ...) APPLY_ENUM_ENTRY(NSPACE, __VA_ARGS__)
*/
/*
#define IS_EMPTY(...) _IS_EMPTY_IMPL(__VA_ARGS__, ALL, OTHER)
#define _IS_EMPTY_IMPL(_1, _2, N, ...) N


#define ENUM_ENTRY(NSPACE, ARG1, ...) {#ARG1, NSPACE::ARG1}
//, ENUM_ENTRY(NSPACE, __VA_ARGS__)
#define _ARG2(_0, _1, _2, ...) _2
#define NARG2(...) _ARG2(__VA_ARGS__, 2, 1, 0)
*/
//#define MAP_ENTRY(NSPACE, ARG1, ...) ({#ARG1, NSPACE::ARG1}, ENUM_ENTRY(NSPACE, ...) )

/*
std::map<std::string,int> m = {
		{"test", 1}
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

/*
template <>
const drain::Enum<Role>::dict_t drain::Enum<Role>::dict= {
		//enum_entry(Role, NONE, USER, GROUP, OTHER, ALL)
		{"NEUTRAL", Role::NONE},
		{"USER", Role::USER},
		{"GROUP", Role::GROUP},
		{"OTHER", Role::OTHER},
		{"ALL", Role::ALL},
		{"E0", IS_EMPTY()},
		//{"E1", IS_EMPTY(345)},
		//{"E2", IS_EMPTY(567, 789, 788)},
};
*/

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
// DRAIN_ENUM_OSTREAM(Mode::DATA);


typedef drain::SingleFlagger<int> ModeFlagger;
typedef drain::MultiFlagger<int>  MultiModeFlagger;

/** The dict itself cannot be declared with DRAIN_ENUM_DICT, as the dict maps (strings) to ints, not enums.
 *
 */
ModeFlagger::dict_t modeDict = {
		DRAIN_ENUM_ENTRY(Mode, DATA),
		DRAIN_ENUM_ENTRY(Mode, SPACE),
		DRAIN_ENUM_ENTRY(Mode, TIME),
};

/*
DRAIN_ENUM_DICT(Mode) = {
	DRAIN_ENUM_ENTRY(Mode, DATA),
};
*/

/*
enum Oper {MIN=8, MAX=16};
template <>
const drain::Enum<Oper>::dict_t  drain::Enum<Oper>::dict = {
		{"MIN",MIN},
		{"MAX",MAX},
};
typedef drain::EnumFlagger<drain::SingleFlagger<Oper> > OperFlagger;
*/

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
// DRAIN_TYPENAME_DEF(Oper);
DRAIN_TYPENAME(Mode); // UNUSED!


DRAIN_TYPENAME(RoleFlagger);
DRAIN_TYPENAME(MultiRoleFlagger);
DRAIN_TYPENAME(ModeFlagger);
DRAIN_TYPENAME(MultiModeFlagger);
//DRAIN_TYPENAME_DEF(OperFlagger);

}

//using namespace drain::image;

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




void run_tests(){

	using namespace drain;

	DRAIN_TEST_EXPECT(RoleFlagger(),  Role::NONE);

	RoleFlagger role;
	DRAIN_TEST_EXPECT(role,  Role::NONE)
	DRAIN_TEST_EXPECT(role.str(), "NONE")

	for (const auto & r: {Role::NONE, Role::USER, Role::GROUP, Role::ALL}){
		drain::Test::expect(RoleFlagger(r), r);
		// Tester::expect(RoleFlagger(r), Enum<Role>::dict.getKey(r));
		// Tester::expect(RoleFlagger(r).str(), r);
		Test::expect(RoleFlagger(r).str(), Enum<Role>::dict.getKey(r));
	}



	std::cerr << __FUNCTION__ << " fd: " << Role::NONE << std::endl;

	//

	//
	// role.set(0); == char * null?

	std::cout << __FUNCTION__ << ' ' << drain::TypeName<RoleFlagger>::str() << '\n';

	role.set("");

	role.set(Role::GROUP);
	assert(role.isSet(Role::GROUP));

	role.set("GROUP");
	assert(role.isSet(Role::GROUP));
	assert(not role.isSet(Role::USER));

	role.set(Role::ALL);
	assert(not role.isSet(Role::USER));
	assert(not role.isSet(Role::GROUP));
	assert(not role.isSet(Role::OTHER));

	MultiRoleFlagger multiRole;
	multiRole.set();
	assert(multiRole.str() == "");

}

int main(int argc, char **argv){



	/*
	drain::Flags2<drain::SingleFlagger<unsigned long> > flags({{"NONE", 16}, {"ERROR", 20}});
	flags.value = 16;
	*/
	// drain::Flags2<drain::MultiFlagger<unsigned long> > multiFlags({{"NEUTRAL",0}, {"USER",1}, GROUP=2, OTHER=4, ALL=USER|GROUP|OTHER}});
	RoleFlagger           roleFlagger;
	MultiRoleFlagger multiRoleFlagger;
	ModeFlagger           modeFlagger(modeDict); // ({{"DATA", Mode::DATA}, {"SPACE", Mode::SPACE}, {"TIME", Mode::TIME}});
	//MultiModeFlagger multiModeFlagger(modeFlagger.getDict());
	MultiModeFlagger multiModeFlagger(modeDict); // ( {{"DATA", Mode::DATA}, {"SPACE", Mode::SPACE}, {"TIME", Mode::TIME}});




	if (argc == 1){
		std::cerr << "Define flags as (key,value) pairs and then assign flags. \n";
		std::cerr << "A flag is a bit or several bits in binary vectors, ie. unsigned integers.\n";
		std::cerr << "This demo imitates setting and resetting file permission flags. \n";
		std::cerr << '\t' << argv[0] << " <key>=<value> [ <key>=<value> <key>=<value> ...]  <x>,<x2>,...\n";
		std::cerr << "Usage:\n\t" << argv[0] << " <key>=<value> [ <key>=<value> <key>=<value> ...]  <x>,<x2>,...\n";
		std::cerr << "Usage:\n\t" << argv[0] << " <key>=<value> [ <key>=<value> <key>=<value> ...]  <x>,<x2>,...\n";
		std::cerr << "Example: " << argv[0] << " WAIT=32 SLEEP=64   96  WAIT SLEEP '' 0 \n";
		//std::cerr<< flags << '\n';
		std::cerr << roleFlagger.getDict() << '\n';
		std::cerr << modeFlagger.getDict() << '\n';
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

	using namespace drain::image;
	//AlignAdapterSVG align;


	/*
	for (int i = 1; i < argc; ++i) {
		//AlignSVG::Owner owner = AlignSVG::Owner::OBJECT;
		AlignSVG::Topol topol = AlignSVG::Topol::OUTSIDE;
		HorzAlign halign = AlignSVG::UNDEFINED_HORZ;
		VertAlign valign = AlignSVG::UNDEFINED_VERT;
		std::list<std::string> args;
		drain::StringTools::split(argv[i], args, ":");
		for (std::string s: args){
			if (drain::Enum<AlignSVG::Topol>::dict.hasKey(s)){
				topol = drain::Enum<AlignSVG::Topol>::dict.getValue(s);
			}
			else if (drain::Enum<HorzAlign>::dict.hasKey(s)){
				halign = drain::Enum<HorzAlign>::dict.getValue(s);
				valign = AlignSVG::UNDEFINED_VERT;
				//align.setAlign(owner, halign);
				align.setAlign(topol, halign);
				std::cerr << align.getAlignStr() << '\n'; // " " << align.alignment <<
			}
			else if (drain::Enum<VertAlign>::dict.hasKey(s)){
				halign = AlignSVG::UNDEFINED_HORZ;
				valign = drain::Enum<VertAlign>::dict.getValue(s);
				// align.setAlign(owner, valign);
				align.setAlign(topol, valign);
				std::cerr << align.getAlignStr() << '\n';  // " " << align.alignment <<
			}
			else {
				std::cerr << "could not interpret: " << s << '\n';
			}
		}

		//align.setAlign(drain::image::AlignSVG::ANCHOR, drain::image::AlignSVG::RIGHT);
		//std::cout << align.getAlignStr() << '\n';
	}
	exit(0);
	*/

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
			setValue(multiRoleFlagger, arg);
			setValue(modeFlagger, arg);
			setValue(multiModeFlagger, arg);
		}

	}




	/*
	drain::StatusFlags statusFlags;
	drain::StatusFlags::add("DEPRECATED");
	statusFlags.set(13);
	std::cout << "status dict: " << statusFlags.getDict() << std::endl;
	std::cout << "status: " << statusFlags.value << '=' << statusFlags << std::endl;
	std::cout << "globalStatus dict: " << statusFlags.getShared().getDict() << std::endl;
	std::cout << "globalStatus: " << statusFlags.getShared().value << '=' << statusFlags.getShared() << std::endl;
	*/

	/*
	Flagster flagster;
	flagster.set(Crit::TIME);
	flagster.set(Oper::MIN);
	flagster.set(Crit::TIME, Oper::MIN);
	// std::cout << flagster << '\n';
	*/

	/*
	 std::cout << "Dict: ";
	flags.keysToStream(std::cout);
	std::cout << '\n';
	 */
	//std::cout << "value: " << flags.value << '\n';

	return 0;
}
