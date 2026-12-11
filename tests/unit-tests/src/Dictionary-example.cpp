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
  REQUIRE: drain/Sprinter.cpp
  pikamake drain/examples/Dictionary-example.cpp


  g ++ -I. drain/examples/Dictionary-example.cpp drain/util/Log.cpp -o Dictionary-example
 */
#include <iostream>
#include <limits>
#include <typeinfo>
#include <stdlib.h>

#include <list>

#include <assert.h>

#include <drain/Sprinter.h>


#include <drain/Dictionary.h>
#include <drain/util/Flags.h>
#include <drain/util/Test.h>
#include <cstring>


//#include <drain/util/Path.h> // Tree tests
//#include <drain/util/Tree.h> // Tree tests

using namespace std;



void tests(){

	typedef drain::Dictionary<std::string,int> dict_t;
	dict_t test({{"orange", 123}, {"apple", 4567}} );

	assert(test.getValue("orange")  == 123);
	assert(test.getKey(4567) == "apple");

	//assert(drain::sprinter(test).str() == "{{\"orange\",123},{\"apple\",4567}}");

	cout << drain::sprinter(test) << endl;
	cout << drain::sprinter((const dict_t::container_t &)test, "[=]", "/|\\") << endl;

}

void run_tests(){

	typedef drain::Dictionary<std::string,int> dict_t;
	dict_t dict({{"orange", 123}, {"apple", 4567}});

	DRAIN_TEST("size", expectEqual, dict.size(), 2);
	DRAIN_TEST("getValue", expectEqual, dict.getValue("orange"), 123);
	DRAIN_TEST("getKey", expectEqual, dict.getKey(4567), "apple");
	DRAIN_TEST("operator[]", expectEqual, dict["apple"], 4567);
	// REVISED: operator()(const V &) returns the key (const K &); earlier the declared return type was const V &
	DRAIN_TEST("operator(): key of a value", expectEqual, dict(123), "orange");
	{
		// REVISED: getValues(list) takes a list of values (earlier a list of keys)
		dict_t::valuelist_t values;
		dict.getValues(values);
		DRAIN_TEST("getValues(list)", expectEqual, drain::sprinter(values).str(), "[123,4567]");
	}
	DRAIN_TEST("hasKey", expectTrue, dict.hasKey("apple"));
	DRAIN_TEST("hasKey: missing", expectFalse, dict.hasKey("pear"));
	DRAIN_TEST("hasValue", expectTrue, dict.hasValue(123));
	DRAIN_TEST("hasValue: missing", expectFalse, dict.hasValue(1));

	// Lenient mode (default): missing returns an empty (default) value
	DRAIN_TEST("lenient getValue: missing key", expectEqual, dict.getValue("pear"), 0);
	DRAIN_TEST("lenient getKey: missing value", expectEqual, dict.getKey(999), "");
	{
		bool thrown = false;
		try {
			dict.getValue("pear", false);
		}
		catch (const std::exception &e){
			thrown = true;
		}
		DRAIN_TEST("strict getValue: missing key throws", expectTrue, thrown);
		thrown = false;
		try {
			dict.getKey(999, false);
		}
		catch (const std::exception &e){
			thrown = true;
		}
		DRAIN_TEST("strict getKey: missing value throws", expectTrue, thrown);
	}

	// Insertion order is preserved
	DRAIN_TEST("keys", expectEqual, drain::sprinter(dict.getKeys()).str(), "[\"orange\",\"apple\"]");
	DRAIN_TEST("values", expectEqual, drain::sprinter(dict.getValues()).str(), "[123,4567]");

	dict.add("pear", 8);
	DRAIN_TEST("add: size", expectEqual, dict.size(), 3);
	dict.add("pear", 9);
	DRAIN_TEST("add: duplicate keys allowed", expectEqual, dict.size(), 4);
	DRAIN_TEST("duplicates: first value returned", expectEqual, dict["pear"], 8);
	dict.set("pear", 10);
	DRAIN_TEST("set: replaces the first", expectEqual, dict["pear"], 10);
	DRAIN_TEST("set: size unchanged", expectEqual, dict.size(), 4);
	dict.set("plum", 11);
	DRAIN_TEST("set: adds a new key", expectEqual, dict.size(), 5);

	DRAIN_TEST("output operator", expectEqual, drain::StringBuilder<>(dict_t({{"a", 1}, {"b", 2}})).str(), "a=1,b=2");

	// NOTE: the copy constructor copies only the separator, not the entries (like that of ReferenceMap).
	dict_t copy(dict);
	DRAIN_TEST("copy constructor: entries not copied", expectEqual, copy.size(), 0);
	dict_t assigned;
	assigned = dict;
	DRAIN_TEST("assignment: entries copied", expectEqual, assigned.size(), 5);
}

namespace drain {

//template <class D, bool E, bool U, class P>
//const OrderedTree<D,E,U,P> OrderedTree<D,E,U,P>::emptyNode;

/// A tree with children in the order they have been inserted.
/**
 *
template <class D, bool EXCLUSIVE=false, bool UNIQUE=true, class P=drain::Path<std::string,'/'> >
class UnorderedTree2 : public drain::Tree<D, EXCLUSIVE, UNIQUE, P> {

public:

	/// Repeated ("inherited") types
	typedef drain::Tree<D,EXCLUSIVE, UNIQUE, P> tree_t;
	typedef typename tree_t::node_data_t node_data_t;
	typedef typename tree_t::path_t path_t;
	typedef typename tree_t::key_t  key_t;
	//typedef typename tree_t::pair_t pair_t;

	// Local types
	typedef UnorderedTree2<D,EXCLUSIVE, UNIQUE, P> unord_tree_t;
	typedef std::pair<key_t,unord_tree_t> unord_pair_t;

	typedef std::list<unord_pair_t> container_t;

	inline
	UnorderedTree2(){};

	inline
	UnorderedTree2(const UnorderedTree2 & tree): tree_t(tree){};

	inline
	UnorderedTree2(const node_data_t & data): tree_t(data){};

	container_t children;

};
 */


}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}



	typedef drain::Dictionary<std::string,int> dict_t;
	dict_t dict;
	//cout << test << endl;
	tests();

	if (argc <= 1){
		cout << "Stores values in a dictionary.\n";
		cout << "Usage:\n  " << argv[0] << " <type-char> [<type-char> <type-char> ... ]\n";
		cout << "Example:  " << argv[0] << "  X=guess \n";
		return 1;
	}

	return 0;
}
