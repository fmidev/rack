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
 * // ,TypeUtils
REQUIRE: drain/{Caster,Log,RegExp,Sprinter,TextStyleVT100,TypeUtils}.cpp
 g ++ -I. drain/examples/Bank-example.cpp drain/util/{Caster,RegExp,Log}.cpp -o Bank-example
  // -I. drain/examples/Bank-example.cpp drain/util/{Caster,Log}.cpp drain/image/{Coordinates,Geometry,Image,ImageOp,ImageOpBank,RunLengthOp,SequentialImageOp}.cpp  -o ImageOpBank-example

 */
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>
#include <stdexcept>

#include <drain/Log.h>
#include <drain/util/Bank.h>
#include <drain/util/Test.h>

class Base {
public:
	int value;
	Base() : value(0) {};
	virtual ~Base(){};
	virtual std::string kind() const { return "Base"; }
};

std::ostream & operator<<(std::ostream & ostr, const Base & base){
	return ostr << base.value << '\n';
}

class InheritedA : public Base {
public:
	std::string name;
	std::string kind() const { return "A"; }
};

class InheritedB : public Base {
public:
	bool bit;
	std::string kind() const { return "B"; }
};

/// Further classes, as the internal source object of a class is shared by all the banks
class InheritedC : public Base {
public:
	std::string kind() const { return "C"; }
};

class InheritedD : public Base {
public:
	std::string kind() const { return "D"; }
};

/// Checks Bank: entries (classes derived from a base class) are registered with keys and cloned by key.
/**
 *  Bank is the basis of the command registry (CommandBank) of Rack.
 */
void run_tests(){

	drain::Bank<Base> bank;

	DRAIN_TEST("initially empty", expectEqual, bank.getMap().size(), 0);
	DRAIN_TEST("initially: no entry", expectFalse, bank.has("eka"));

	// Internal entries: the source is a (static) instance of the class
	InheritedA & a = bank.add<InheritedA>("eka");
	InheritedB & b = bank.add<InheritedB>("toka");
	DRAIN_TEST("add: size", expectEqual, bank.getMap().size(), 2);
	DRAIN_TEST("add: has first", expectTrue, bank.has("eka"));
	DRAIN_TEST("add: has second", expectTrue, bank.has("toka"));
	DRAIN_TEST("add: no third", expectFalse, bank.has("kolmas"));
	DRAIN_TEST("add: returns the source", expectTrue, &bank.get("eka") == &a);
	DRAIN_TEST("add: source of the second", expectTrue, &bank.get("toka") == &b);
	DRAIN_TEST("get: actual class, first", expectEqual, bank.get("eka").kind(), "A");
	DRAIN_TEST("get: actual class, second", expectEqual, bank.get("toka").kind(), "B");

	// Keys
	{
		const drain::Bank<Base>::key_set_t & keys = bank.getKeys();
		DRAIN_TEST("keys: count", expectEqual, keys.size(), 2);
		DRAIN_TEST("keys: first", expectEqual, *keys.begin(), "eka");
		DRAIN_TEST("keys: in order", expectEqual, *keys.rbegin(), "toka");
	}

	// Cloning
	Base & c = bank.clone("toka");
	DRAIN_TEST("clone: actual class", expectEqual, c.kind(), "B");
	DRAIN_TEST("clone: is not the source", expectTrue, &c != &bank.get("toka"));
	c.value = 876;
	DRAIN_TEST("clone: modification does not affect the source", expectEqual, bank.get("toka").value, 0);
	DRAIN_TEST("clone: assignment", expectEqual, (bank.clone("eka").value = 5), 5);

	// Setting the source: the clones made afterwards inherit its values
	bank.get("eka").value = 12345;
	DRAIN_TEST("source: modified", expectEqual, bank.get("eka").value, 12345);
	DRAIN_TEST("source: clone inherits the value", expectEqual, bank.clone("eka").value, 12345);
	DRAIN_TEST("source: first clone unchanged", expectEqual, c.value, 876);

	// Cloner access
	{
		drain::ClonerBase<Base> & cloner = bank.getCloner("eka");
		DRAIN_TEST("cloner: source", expectTrue, &cloner.getSource() == &bank.get("eka"));
		DRAIN_TEST("cloner: counts the clones", expectTrue, cloner.count() >= 2);
	}

	// External entries are copied from an instance
	InheritedC c0;
	c0.value = 42;
	bank.addExternal(c0, "external");
	DRAIN_TEST("external: has", expectTrue, bank.has("external"));
	DRAIN_TEST("external: value copied", expectEqual, bank.get("external").value, 42);
	DRAIN_TEST("external: actual class", expectEqual, bank.get("external").kind(), "C");
	c0.value = 43;
	DRAIN_TEST("external: later changes of the instance are not seen", expectEqual, bank.get("external").value, 42);
	DRAIN_TEST("external: clone", expectEqual, bank.clone("external").value, 42);

	// Same class with another key
	bank.add<InheritedD>("neljas");
	DRAIN_TEST("class under two keys: first", expectEqual, bank.get("neljas").kind(), "D");
	bank.get("neljas").value = 4;
	DRAIN_TEST("class under two keys: size", expectEqual, bank.getMap().size(), 4);

	// Missing entries
	{
		bool thrown = false;
		try {
			bank.get("missing");
		}
		catch (const std::runtime_error & e){
			thrown = true;
		}
		DRAIN_TEST("get: missing key throws", expectTrue, thrown);

		thrown = false;
		try {
			bank.clone("missing");
		}
		catch (const std::runtime_error & e){
			thrown = true;
		}
		DRAIN_TEST("clone: missing key throws", expectTrue, thrown);

		thrown = false;
		try {
			bank.getCloner("missing");
		}
		catch (const std::runtime_error & e){
			thrown = true;
		}
		DRAIN_TEST("getCloner: missing key throws", expectTrue, thrown);
	}

	// Output: key:value of the source for each entry
	{
		std::stringstream sstr;
		sstr << bank;
		DRAIN_TEST("output", expectEqual, sstr.str(), "eka:12345\n\nexternal:42\n\nneljas:4\n\ntoka:0\n\n");
	}
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	drain::Bank<Base> bank;

	InheritedA a0;
	InheritedB b0;
	bank.addExternal(a0, "first");
	bank.addExternal(b0, "second");

	bank.add<InheritedA>("eka");
	bank.add<InheritedB>("toka");

	Base & c = bank.clone("toka");
	c.value = 876;

	std::cout << (bank.clone("eka").value = 5) << "  " << '\n';

	if ((argc == 1)||(argc > 3)){
		std::cout << "Demonstrates Bank by setting the value of an entry.\n";
		std::cout << "Usage:\n  " << argv[0] << " test\n";
		std::cout << "Example\n";
		std::cout << argv[0] << ' ' << bank.getMap().begin()->first << ' ' << 12345 << '\n';
	}

	if (argc == 3){
		if (bank.has(argv[1]))
			bank.get(argv[1]).value = atoi(argv[2]);
		else {
			std::cout << "Entry not found, key=" << argv[1] << '\n';
			return 1;
		}
	}

	std::cout << "Current entries and values\n";
	typedef  drain::Bank<Base>::map_t bank_map_t;
	const bank_map_t & m = bank.getMap();
	for (bank_map_t::const_iterator it = m.begin(); it != m.end(); ++it){
		std::cout << it->first << ' ' << it->second->getSource() << '\n';
	}

	return 0;
}
