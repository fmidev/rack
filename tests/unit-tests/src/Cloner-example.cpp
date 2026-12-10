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
 REQUIRE:
  g ++ -I. drain/examples/Cloner-example.cpp  -o Cloner-example
 */ // drain/util/{Cloneraster,Log}.cpp
#include <cstring>
#include <iostream>
#include <sstream>
#include <stdexcept>

#include <drain/Log.h>
#include <drain/util/Cloner.h>
#include <drain/util/Test.h>

using namespace drain;

struct BaseThing {

	BaseThing() : x(0.0) {};

	virtual
	~BaseThing(){};

	virtual
	const std::string & getName() const = 0;

	double x;
};

std::ostream & operator<<(std::ostream & ostr, const BaseThing & a){
	ostr << a.getName() << ':' << a.x;
	return ostr;
};


struct RealThing : public BaseThing {

	RealThing(const std::string & name = "I am real!") : name(name) {
	};

	inline
	const std::string & getName() const {
		return name;
	};

	const std::string name;

};

template <class T>
struct SomeCarrier {

	typedef ClonerBase<T> cloner_base_t;

	SomeCarrier(cloner_base_t & x): cloner(x){
	}

	cloner_base_t & cloner;
};

void myFunc(SomeCarrier<BaseThing> & x){
	// Recommended:
	//LocalCloner<BaseThing> loner(x.cloner);
	// Not recommended (new object will stay ptr container but probably become unused)
	BaseThing & loose = x.cloner.getCloned();
	std::cout << __FUNCTION__ << ':' << loose << std::endl;
}

/// A source for a cloner, with "unknown" actual class.
ClonerBase<BaseThing> & getMyCloner(){
	static Cloner<BaseThing, RealThing> cloner;
	return cloner;
}

/// Checks cloning: instances are created from the source, kept in the cloner and can be dropped.
/**
 *  Cloner is the basis of drain::Bank and thus of the command registry (CommandBank) of Rack.
 */
void run_tests(){

	// Source and clones
	{
		Cloner<BaseThing, RealThing> cloner;
		const ClonerBase<BaseThing> & base = cloner;

		DRAIN_TEST("initially no clones", expectEqual, base.count(), 0);
		DRAIN_TEST("source: name", expectEqual, base.getSource().getName(), "I am real!");
		DRAIN_TEST("source: initial value", expectEqual, base.getSource().x, 0.0);

		BaseThing & first = cloner.getCloned();
		DRAIN_TEST("clone: counted", expectEqual, base.count(), 1);
		DRAIN_TEST("clone: has the source's name", expectEqual, first.getName(), "I am real!");
		DRAIN_TEST("clone: is not the source", expectTrue, &first != &cloner.getSource());

		cloner.getCloned();
		cloner.getCloned();
		DRAIN_TEST("clones are kept in the cloner", expectEqual, base.count(), 3);

		// Clones are copies of the source at the moment of cloning
		cloner.getSource().x = 2.0;
		BaseThing & second = cloner.getCloned();
		DRAIN_TEST("clone: copy of the modified source", expectEqual, second.x, 2.0);
		DRAIN_TEST("clone: earlier clone not changed", expectEqual, first.x, 0.0);

		second.x = 3.0;
		DRAIN_TEST("clone: modification does not affect the source", expectEqual, cloner.getSource().x, 2.0);

		cloner.getSource().x = 4.0;
		DRAIN_TEST("clone: modification of source does not affect clones", expectEqual, second.x, 3.0);
		DRAIN_TEST("clone: next clone has the new value", expectEqual, cloner.getCloned().x, 4.0);
	}

	// Cloner entries: index and drop
	{
		Cloner<BaseThing, RealThing> cloner;
		ClonerBase<BaseThing>::entry_t entry = cloner.getClonerEntry();
		DRAIN_TEST("entry: counted", expectEqual, cloner.count(), 1);
		DRAIN_TEST("entry: retrievable by index", expectTrue, &cloner.getCloned(entry.first) == entry.second);

		ClonerBase<BaseThing>::entry_t entry2 = cloner.getClonerEntry();
		DRAIN_TEST("entry: different index", expectTrue, entry.first != entry2.first);

		DRAIN_TEST("drop: existing", expectTrue, cloner.drop(entry.first));
		DRAIN_TEST("drop: count decreases", expectEqual, cloner.count(), 1);

		bool thrown = false;
		try {
			cloner.getCloned(entry.first);
		}
		catch (const std::runtime_error & e){
			thrown = true;
		}
		DRAIN_TEST("dropped entry: exception", expectTrue, thrown);

		// Dropping a missing entry prints a note and returns false
		DRAIN_TEST("drop: missing", expectFalse, cloner.drop(entry.first));
		DRAIN_TEST("drop: the other remains", expectEqual, cloner.count(), 1);
	}

	// Construction with a source object, and copy construction
	{
		Cloner<BaseThing, RealThing> named(RealThing("custom"));
		named.getSource().x = 7.0;
		DRAIN_TEST("source constructor: name", expectEqual, named.getCloned().getName(), "custom");

		Cloner<BaseThing, RealThing> copy(named);
		DRAIN_TEST("copy: source name", expectEqual, copy.getSource().getName(), "custom");
		DRAIN_TEST("copy: source value", expectEqual, copy.getSource().x, 7.0);
		DRAIN_TEST("copy: clones are not copied", expectEqual, copy.count(), 0);
		DRAIN_TEST("copy: original keeps its clones", expectEqual, named.count(), 1);
	}

	// Through a base class reference, without knowing the actual class
	{
		ClonerBase<BaseThing> & someCloner = getMyCloner();
		SomeCarrier<BaseThing> carrier(someCloner);
		const size_t n = someCloner.count();
		myFunc(carrier);
		DRAIN_TEST("function: clone left in the cloner", expectEqual, someCloner.count(), n + 1);
		DRAIN_TEST("static cloner: source", expectEqual, someCloner.getSource().getName(), "I am real!");
	}
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	ClonerBase<BaseThing> & someCloner = getMyCloner();
	SomeCarrier<BaseThing> reijo(someCloner);

	someCloner.getCloned(); // Not using it...
	someCloner.getCloned(); // Not using it...
	someCloner.getCloned(); // Not using it...

	std::cout << __FUNCTION__ << " someCloner size: " << someCloner.count() << std::endl;

	/// Inside function, original object of type RealThing will be instantiated.
	myFunc(reijo);

	std::cout << __FUNCTION__ << " someCloner size: " << someCloner.count() << std::endl;

	ClonerBase<BaseThing> & cloner = getMyCloner();
	std::cout << cloner.getCloned() << std::endl; // 0

	BaseThing & original = cloner.getSource();
	original.x = 2.0;

	BaseThing & toka = cloner.getCloned();
	std::cout << toka << std::endl; // 2

	toka.x = 3.0;
	std::cout << toka << std::endl; // 3

	cloner.getSource().x = 4.0;
	std::cout << cloner.getCloned() << std::endl; // 4

	return 0;
};
