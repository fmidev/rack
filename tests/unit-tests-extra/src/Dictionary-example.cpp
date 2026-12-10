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
