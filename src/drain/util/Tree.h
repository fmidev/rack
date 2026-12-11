/*

MIT License

Copyright (c) 2017 FMI Open Development / Markus Peura, first.last@fmi.fi

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

*/
/*
Part of Rack development has been done in the BALTRAD projects part-financed
by the European Union (European Regional Development Fund and European
Neighbourhood Partnership Instrument, Baltic Sea Region Programme 2007-2013)
*/

#ifndef DRAIN_TREE_NAME
#warning "Use TreeOrdered.h or TreeUnordered.h to include this file."
#endif


#include <iterator>
#include <string>
#include <map>


#include <drain/Log.h>
#include <drain/TypeName.h>
#include <drain/TypeUtils.h>
#include <drain/Variable.h>  // NEW 2025 to support several types of initializer_list, not only pair<char*,char*>


#include "Path.h"

#include "TreeUtils.h"

namespace drain {



/// A templated class for directed rooted trees.
/**
 *  This file provides templates of for basic types of trees (directed rooted trees):
 *
 *   - OrderedTree – std::map<>
 *   - OrderedMultiTree – std::multimap
 *   - UnorderedTree – std::list
 *   - UnorderedMultiTree – std::list
 *
 * \tparam T - node type, containing user-designed data implementing clear(), size() and empty() for future compatibility.
 * \tparam EXCLUSIVE - node can contains either data or children but not both (JSON-like convention)
 * \tparam P - applied path structure, like std::list – must implement empty() both for path and keys (path elements)
 *
 * Data:
 *
 * The nodes in a tree contain user defined data, the type of which is given as template T.
 *
 *   Currenty, data Concept is requires the following methods:
 *   - clear() – resetting the data to default initial (empty) value.
 *   - empty() – returning true if the data is empty, or can be identified with empty.
 *
 *  A tree is EXCLUSIVE, if a node contains either data or children. For example, a JSON tree is EXCLUSIVE and an XML tree is not (a tag can containg attributes (data) and
 *  inner tages (children).
 *
 *   Further, each type listed above has two variants:
 *   - inclusive (implicit, default) – each node may contain data and child nodes.
 *   - exclusive – each node may contain data or child nodes, but not both.
 *   In the code, both data and children exist as members but in
 *   exclusive trees data is automatically cleared if children are added, and
 *   inversely, chilren are cleared (removed) if data is assigned.
 *
 *  Limitation: in OrderedTree the children are in a std::map, and threrefore each child
 *  of a node has a unique key.
 *  In UnorderedTree there may be children having the same key.
 *
 *  Addressing:
 *
 *  tree(path) return a descendant
 *  tree[path_element] returns childs only (complains separators, for some time)
 *
 *  Child nodes can be addressed with operator[] with std::string valued keys:
 *  \code
 *  OrderedTree<std::string> tree;
 *  t["first"] = "Hello!";
 *  t["second"] = "Another greeting...";
 *  \endcode
 *
 *  As the operator[] returns a reference, it may be used recursively:
 *  \code
 *  OrderedTree<std::string> & subTree1 = t["first"]["child"]["grandChild"];
 *  \endcode
 *
 *  Tree also recognizes a path separator, which is '/' by default.
 *  Hence, the node created in the above example could be likewise
 *  created or addressed as:
 *  \code
 *  OrderedTree<std::string> & subTree = t("first/child/grandChild");        // equivalent
 *  \endcode
 *
 *  One may iterate the children directly:
 *  \code
 *  for (auto & entry: tree){
 *    std::cout << entry.first << ':' << entry.second << '\n';
 *  }
 *  \endcode
 *
 *
 *  Each node contains data of type T. It may be unused (empty), that is, a node can be used only as a branching point.
 *
 *  \code
 *  OrderedTree<std::string> t;
 *  t.data = "Hello world";
 *  std::string s = t;  // Now contains "Hello world".
 *  \endcode
 *  (Direct assignments to and from the node data has been supported, but is now \b disabled for c++
 *  compatibility reasons.)
 *
 *  Also direct referencing of the node data is now \b disabled:
 *  \code
 *  Tree<std::string> t;
 *  t = "Hello world";
 *  Tree<std::string> &r = t; // Refers to tree.
 *  std::string &s = t;       // Refers to data, "Hello world".
 *  \endcode
 *
 *
 *  \tparam T – node data type
 *  \tparam EXCLUSIVE - a node may contain either data or children but not both.
 */

template <class T, bool EXCLUSIVE=false, class P=drain::Path<std::string,'/'> > // , class C=std::less<std::string>
class DRAIN_TREE_NAME { // : public AmbiValue<T,typename P::elem_t> { //: public TreeBase {
public:

	typedef drain::DRAIN_TREE_NAME<T,EXCLUSIVE,P> tree_t; //,C
	typedef T node_data_t;
	typedef P path_t;
	typedef typename path_t::elem_t key_t; // deprecating?
	typedef typename path_t::elem_t path_elem_t;

	typedef std::pair<key_t,tree_t> pair_t;

	typedef DRAIN_TREE_CONTAINER(key_t,tree_t) container_t;

	typedef typename container_t::iterator iterator;
	typedef typename container_t::const_iterator  const_iterator;

	/// Default constructor.
	inline
	DRAIN_TREE_NAME(){}; // :  separator(separator) {}; //parent(*this),

	/// Copy constructor; copy only node data at the root.
	inline
	DRAIN_TREE_NAME(const node_data_t &data) : data(data){}; //, separator(t.separator) {}; //parent(*this),

	/// Copy constructor; copy only node data at the root.
	inline
	DRAIN_TREE_NAME(const DRAIN_TREE_NAME &t) : data(t.data){}; //, separator(t.separator) {}; //parent(*this),

	virtual inline
	~DRAIN_TREE_NAME(){};


	/// Contents (data) of the node.
	node_data_t data;

	/// Default implementation. To be redefined (template-implemented).
	/**
	 *   This default applies to many STL types, like string, vector, set and list.
	 */
	static inline
	bool dataEmpty(const node_data_t & data){
		return data.empty();
	};

	inline
	bool dataEmpty() const {
		return dataEmpty(data);
	};

	// AMBIVALUED
	virtual inline
	bool hasMultipleData() const {
		// Return false, if own, local data (explain ??)
		// return data.empty(); //???
		return dataEmpty();
	};

	virtual inline
	const node_data_t & getData() const {return data;};

	virtual inline
	node_data_t & getData(){return data;};

	virtual inline
	const node_data_t & getData(const key_t & key) const {
		return retrieveChild(key).data;
	};

	virtual inline
	node_data_t & getData(const key_t & key){
		return retrieveChild(key).data;
	};



	/// Iterator interface enables for-each type iteration.
	/**
	 *    for (const auto & entry: tree){
	 *       // ...
	 *    }
	 *
	 */

	/// Child iterator pointing to the first child.
	inline
	typename container_t::const_iterator begin() const { return children.begin(); };

	/// Child iterator pointing beyond the last child.
	inline
	typename container_t::const_iterator end() const { return children.end(); };

	/// Child iterator pointing to the first child.
	inline
	typename container_t::iterator begin(){ return children.begin(); };

	/// Child iterator end.
	inline
	typename container_t::iterator end(){ return children.end(); };


	/// True, if this tree type can either children or node data, but not both.
	/**
	 *  A JSON structure is implemented as an EXCLUSIVE tree: a node contains either a subtree or a value (FlexibleMap).
	 *
	 *   \see TreeExamples
	 */
	static inline
	bool isExclusive(){
		return EXCLUSIVE;
	}

	/// True, if this tree type can contain children with a same key (path element).
	/**
	 *  Compile-time information, mirroring the macro DRAIN_TREE_MULTI (defined while this variant is being compiled).
	 *  The implementations of this class use the macros directly (#ifdef), because the container interfaces differ.
	 */
	static inline
	bool isMultiple(){
		#ifdef DRAIN_TREE_MULTI
		return true;
		#else
		return false;
		#endif
	}

	/// True, if the keys of the children of a node are stored in an ordered structure (that is, std::map or std::multimap).
	/**
	 *  Compile-time information, mirroring the macro DRAIN_TREE_ORDERED .
	 */
	static inline
	bool isOrdered(){
		#ifdef DRAIN_TREE_ORDERED
		return true;
		#else
		return false;
		#endif
	}


	/// Copies the data of another node. Does not copy the children.
	/**
	 *  Default use to reset a node (re-initialize its data).
	 *
	 */
	// TODO: what to do with the separator?
	inline
	tree_t &operator=(const tree_t &t){
		// std::cerr << "op=() 1\n";
		if (&t != this){
			data = t.data;
			//if (EXCLUSIVE){ ...or consider deep copy?
			clearChildren();
			//}
		}
		return *this;
	};

	/// Assigns value to contents.
	// Needed? See next.
	/* THIS CAUSES PROBLEMS. with int x = tree; vs. tree = x;
	inline
	tree_t & operator=(const node_data_t &v){
		data = v;
		if (EXCLUSIVE){
			clearChildren();
		}
		return *this;
	};
	*/


	/// Assigns a value to contents.
	/**
	 *   This may be redefined in derived classes.
	 *   For example, assigning a value of certain class may cause adding a specific child element instead of assigning to data (the default, here).
	 */
	template <class T2>
	inline
	tree_t & operator=(const T2 &v){
		// std::cerr << "op=() 2\n";
		data = v;
		if (EXCLUSIVE){
			clearChildren();
		}
		return *this;
	}


	// This may cause problems, as non-template, and forces implementation of .data = std::string(str).
	inline
	tree_t & operator=(const char *str){
		return this->operator=(std::string(str));
	}


	/// Assign tree structure (of depth one).
	/**
	 *   Default implementation: assign new nodes (children).
	 *
	 */
	template <typename K, typename V>
	inline  // 2025/01 experimental.
	tree_t & operator=(std::initializer_list<std::pair<K,V> > l){
		for (const auto & entry: l){
			*this << entry;
		}
		return *this;
	}

	/// Assign tree structure (of depth one).
	/**
	 *   Default implementation: assign new nodes (children).
	 *
	 *   Examples of overriding:
	 *   - TreeXML::operator=()
	 *   - TreeSVG::operator=()
	 *
	 */
	inline 	// 2025/01 experimental.
	tree_t & operator=(std::initializer_list<std::pair<const char *,const Variable> > l){
		if (EXCLUSIVE){
			clearData();
		}
		for (const auto & entry: l){
			this[entry.first] = entry.second;
		}
		return *this;
	}

	/// Assign data.
	/**
	 *  If initializer list elements are not pairs, assign it to node data.
	 *
	 *  2025/01 experimental.
	 */
	template <typename V>
	inline
	tree_t & operator=(const std::initializer_list<V> & l){
		if (EXCLUSIVE){
			clearChildren();
		}
		this->data = l;
		return *this;
	}

	/// Experimental. Given pair<elem, data> assigns child[elem] = data;
	// See operator<<() below.
	typedef std::pair<key_t,node_data_t> node_pair_t;


	/// Experimental. Given pair(elem, data) assigns child[elem] = data;
	inline
	tree_t & operator<<(const node_pair_t & entry){
		if (EXCLUSIVE){
			clearData();
		}
		tree_t & child = retrieveChild(entry.first);
		child.data = entry.second;
		return child;
	}

	/// Return a reference to node data.
	inline
	operator const node_data_t &() const {
		return data;
	};

	/// Return a reference to node data.
	/**
	 *   Handy in functions of type fct(N & node) .
	 */
	inline
	operator node_data_t &(){
		return data;
	};


	/// NEW 2025 templated child addressing operator
	/**
	 *  Allows using EnumDict enums as keys, for example.
	 *
	 */
	template <class K>
	inline
	tree_t & operator[](const K & key){
		return retrieveChild(getKey(key)); // 2026/02
		//return retrieveChild(key); // OLD
	}

	/// NEW 2025 templated child addressing operator
	template <class K>
	inline
	const tree_t & operator[](const K & key) const {
		return retrieveChild(getKey(key)); // 2026/02
		// return retrieveChild(key); // OLD
	}


	/// Returns a descendant. Creates one if not existing already.
	/**
	 *  \param path - the path from the current node to the child node.
	 *
	 *  This function, using native path_t type, should be reserved for this semantic
	 *  by not redefining (specialising) this function in template classes.
	 */
	inline
	tree_t & operator()(const path_t & path){
		/*
		if (superDebug){
			std::cout << __FILE__ << "tree_t & operator()(const path_t & path)" << '\n';
		}
		*/
		return get(path.begin(), path.end());
	}

	/// Returns a descendant. Creates one if not existing already.
	/**
	 *  \param arg - the path from the current node to the child node.
	 *
	 *  This function, not using native path_t type, can be redefined in template classes.
	 *  For example, an important attribute can be set using this method.
	 *
	 *  However, operator()(const char *arg) should be redefined to produce equivalent
	 *  result with <code>const string &arg</code>.
	 */
	template <class S>
	inline
	tree_t & operator()(const S & arg){
		return operator()(path_t(arg));
	}

	/// Redirects the call to operator()(const std::string & arg) .
	/**
	 *  \param arg - by default, the path from the current node to the child node.
	 */
	inline
	tree_t & operator()(const char *arg){
		return operator()(path_t(arg));
		// return operator()(std::string(arg));
	}

	/// Returns a descendant if that exists, else returns an empty node. Otherwise like non-const counterpart.
	/**
	 *  \param path - the path from the current node to the child node.
	 *
	 *  This function, using *native* path_t type, should be reserved for this semantic
	 *  by not redefining (specialising) this function in template classes.
	 */
	inline
	const tree_t & operator()(const path_t & path) const {
		return get(path.begin(), path.end());
	}

	/// Returns a descendant if that exists, else returns an empty node. Otherwise like non-const counterpart.
	template <class S>
	inline
	const tree_t & operator()(const S & arg) const {
		return operator()(path_t(arg));
	}

	/// Redirects the call to operator()(const std::string & arg) .
	inline
	const tree_t & operator()(const char *arg) const {
		return operator()(path_t(arg));
		//return operator()(std::string(arg));
	}

	/// Clear children and node data.
	/**
	 *  \see erase()
	 *  \see clearChildren()
	 *  \see clearData()
	 */
	inline
	void clear(){
		clearData();
		clearChildren();
	};

	/**
	 *  \see clear()
	 *  \see clearChildren()
	 *  \see erase()
	 */
	inline
	void clearData(){
		// Future option: data.clear() (applies to many stl classes, like strings and containers)
		data = getEmpty().data;
	};

	/// Clears the children of this node. Does not clear data.
	/**
	 *  \see clearData()
	 *  \see clear()
	 *  \see erase()
	 */
	inline
	void clearChildren(){ // RAISE/virtualize
		children.clear();
	};


	/// Deletes a descendant node and hence its subtrees.
	/**
	 *  As opposite of clear() which focuses on a (current) node, this function refers to a descendant.
	 *
	 *  \see clear()
	 */
	// ??-> If an ending slash is included, then groups but no datasets will be erased. (?)
	void erase(const path_t & path){ // RAISE/virtualize

		// drain::Logger mout(__FILE__, __FUNCTION__);

		// Idea: first assign the leaf, and step one back.
		typename path_t::const_iterator pit = path.end();
		if (pit == path.begin())
			return;
		else {
			// Move 'it' back one step, to point to the leaf (the last element in chain).
			--pit;

			// Safe (identity) if it == path.begin():
			tree_t & parent = this->get(path.begin(), pit);

			#ifdef DRAIN_TREE_ORDERED  // map

			// Erases all the children with the key (a multimap may have several).
			parent.children.erase(*pit);

			#else

			//drain::Logger(__FILE__, __LINE__, __FUNCTION__).error("unimplemented code");
			// REVISED: the children of the parent (the owner of the leaf) are searched. Earlier, 'children' of this node
			// were searched: erasing deeper than the first level did nothing, and, if the leaf key happened to match
			// a first-level key, an iterator of the wrong container was passed to parent.children.erase() (undefined behaviour).
			// REVISED: also a multiple tree: all the children with the key are erased (like with the multimap, above).
			for (auto it = parent.children.begin(); it != parent.children.end(); ){
				if (it->first == *pit){
					it = parent.children.erase(it);
				}
				else {
					++it;
				}
			}


			#endif

			//parent.eraseChild(*it);

		}

	}

	/// GENERAL (independent from container type)
	/// Empty "default" node; typically initialized with empty data as well.
	virtual inline
	const tree_t & getEmpty() const {
		return emptyNode;
	}

	// Ambiguous?
	/// Check if the tree node has empty data and no children.
	virtual inline
	bool empty() const {
		//return (data.empty() && !hasChildren());
		return (dataEmpty() && !hasChildren());
	};

	inline
	bool hasChildren() const {
		return !children.empty();
	}

	/// The number of children with name key.
	/**
	 * 	Checks how many immediate descendants with name \c key exist.
	 *
	 *  A multiple tree may have more than one children with the same name.
	 *   \see OrderedMultiTree, UnorderedMultiTree
	 *
	 *  With simple trees, use the faster hasChild(const key_t &key).
	 *   \see OrderedTree
	 *   \see UnorderedTree.
	 *
	 *
	 *   \return – the number of children with name 'key'.
	 */
	virtual inline
	int hasChildren(const key_t &key) const {

		#ifdef DRAIN_TREE_ORDERED  // map or multimap

		// Native (log N) search: 0 or 1 for a map, and the number of equal keys for a multimap
		return children.count(key);

		#else // list: brute-force search

		size_t count = 0;
		for (const auto & entry: children){
			if (entry.first == key){
				++count;
			}
		}
		return count;

		#endif

	};

	/// Check if the tree node has a direct descendant with name \c key.
	/**
	 *   A multiple tree may have more than one children with the same name.
	 *   With them, consider hasChildren(const key_t &key) .
	 *   \see OrderedMultiTree
	 *   \see UnorderedMultiTree
	 *
	 *   \return – the number of children with name 'key'.
	 */
	virtual inline
	bool hasChild(const key_t &key) const {

		#ifdef DRAIN_TREE_ORDERED
		// map -> native (NlogN) search

		return (children.find(key) != children.end());

		#else
		// list -> brute-force search

		for (const auto & entry: children){
			if (entry.first == key){
				return true;
			}
		}
		return false;

		#endif
	};


	template <typename K>
	inline
	bool hasChild(const K &key) const {
		return hasChild(getKey(key)); // 2025
		// return hasChild(static_cast<key_t>(key)); // OLDISH
	}


	inline
	bool hasPath(const path_t & path) const {
		return hasPath(path.begin(), path.end());
	}


	/// Means for automatically setting something, for example the type of a node.
	/**
	 *  For example the default type of a node can be set based on the type of the host node.
	 *
	 *  \see TreeHTML::initChild()
	 *
	 *  Future option: also key (of type const key_t &) is considered
	 */
	inline // consider static ?
	void initChild(tree_t &) const { //  child
	}


	static
	void generateKey(const tree_t & tree, typename P::elem_t & key);

	/// Add a child with an automatically generated key (path element).
	/**
	 *  For example, specialized methods may generate a key (path element) automatically.
	 *  \see TreeHTML::addChild()
	 */
	tree_t & addChild(){ // NEW 2026
		typename P::elem_t key;
		generateKey(*this, key);
		//return addChild(key_t());
		return addChild(key);
	}

	/**
	 *   Behaviour of this function varies as follows:
	 *
	 *   - OrderedTree: return child named \c key, if exists
	 *   - UnorderedTree, MULTIPLE:  return the first child named \c key, if exists, else create one.
	 *   - UnorderedTree, UNIQUE==false: always create a new child named \c key and return it.
	 *
	 *   If UNORDERED and not MULTIPLE, reuse existing nodes.
	 *
	 */
	//  retrieve

	/// Ensure that a child node with given key exists. For MULTIPLE, always add one.
	/**
	 *   If UNORDERED and not MULTIPLE, reuse existing nodes.
	 *   Behaviour of this function varies as follows:
	 *
	 *   - OrderedTree, UnorderedTree: create a child, if nonexistent.
	 *   - OrderedMultiTree, UnorderedMultiTree: always add a child.
	 *
	 */
	tree_t & addChild(const key_t & key){ // 2026/01 : explicit arg

		if (key.empty()){ // Should be exceptional... Warning?
			std::cerr << typeid(tree_t).name() << std::endl;
			throw std::runtime_error(drain::StringBuilder<':'>(__FILE__,__FUNCTION__, " empty key (ADD static child counter based naming)"));
			return *this;
		}

		if (EXCLUSIVE){
			// EXCLUSIVE = either data or children... so drop data now.
			this->clearData();
		}

		#ifdef DRAIN_TREE_ORDERED

		#ifndef DRAIN_TREE_MULTI
		// Unique keys: return the child if it exists
		iterator it = children.find(key);
		if (it != children.end()){
			return it->second;
		}
		#endif

		// REVISED: a multimap (OrderedMultiTree) always adds a child. Earlier, the existing child was returned also
		// for the multiple tree, hence OrderedMultiTree behaved like OrderedTree.
		#ifdef DRAIN_TREE_MULTI
		// NOTE: no position hint: with a hint (begin()), a multimap would place the new child *before* the existing ones
		// of the same key, reversing their order; without a hint, children with equal keys remain in the order of adding.
		iterator child_it = children.insert(pair_t(key, tree_t()));
		#else
		iterator child_it = children.insert(children.begin(), pair_t(key, tree_t()));
		#endif
		tree_t & child = child_it->second;
		initChild(child);
		return child;

		#else

		#ifndef DRAIN_TREE_MULTI
		// Unique keys: return the child if it exists (brute-force search)
		for (auto & entry: children){
			if (entry.first == key){
				return entry.second;
			}
		}
		#endif

		// Add a child.
		children.push_back(pair_t(key, tree_t()));
		tree_t & child = children.back().second;
		initChild(child);
		return child;

		#endif
	};

	/// Converts argument to std:string and calls addChild()
	/**
	 *   \tparam E - class other than std:string
	 */
	template <typename E>
	inline
	tree_t & addChild(const E & key){
		// Cast ensures forwarding to main function
		//return addChild(static_cast<key_t>(getKey(key)));
		return addChild(getKey(key));
	}



	///  Push in the front. This is only available for unordered trees.
	inline
 	tree_t & prependChild(){
		return prependChild(key_t());
 	}


	// Push in the front. This is only available for ordered trees.
	/// Converts argument to std:string and calls addChild()
	/**
	 *   \tparam E - class other than std:string
	 */
	template <typename E>
	inline
	tree_t & prependChild(const E & key){
		return prependChild(getKey(key));
	}


	//virtual
	tree_t & prependChild(const key_t & key){ // 2026/01 explicit arg

		#ifdef DRAIN_TREE_ORDERED

 		return addChild(key);

		#else

 		if (key.empty()){ // Should be exceptional... Warning?
			throw std::runtime_error(drain::StringBuilder<':'>(__FILE__,__FUNCTION__, " empty key (ADD static child counter based naming"));
			return *this;
		}

		if (EXCLUSIVE){
			this->clearData();
		}

		// Try searching first. So, does not reposition (delete and prepend) if exists.
		#ifndef DRAIN_TREE_MULTI
		for (auto & entry: children){
			if (entry.first == key){
				return entry.second;
			}
		}
		#endif

		// Add:
		children.push_front(pair_t(key, tree_t()));
		tree_t & child = children.front().second; //children.insert(children.begin(), pair_t(key, tree_t()))->second;
		initChild(child);
		return child;
		//return children.back().second;
		#endif

	};

	/// Shorthand for prependChild().
	inline
	tree_t & operator++(){
		return prependChild();
	}

	/// Shorthand for appendChild().
	inline
	tree_t & operator++(int){ // int: dummy arg
		return addChild();
	}


	// Functions perhaps less relevant ....................................

	/// Returns the map containing the children.
	/**
	 *   This is useful for example for map::swap ?
	 */
	inline
	container_t & getChildren() { return children; };

	/// Returns the map containing the children.
	inline
	const container_t & getChildren() const { return children; };



	// New
	/// Fast access to data, applied widely in TreeXML (HTML/SVG)
	inline
	const node_data_t *operator->() const {
		return &data;
	};

	/// Fast access to data, applied widely in TreeXML (HTML/SVG)
	inline
	node_data_t *operator->(){
		return &data;
	};


	/// Replace children (but no data?)
	inline
	void swap(tree_t &t){
		children.swap(t.children);
		swapData(t.data);
	}

	/// User should redefine (implement) this function for applied node types.
	void swapData(node_data_t &node){
		if (!(dataEmpty() && dataEmpty(node))) { // REVISED: was dataEmpty(node.empty), which never compiled
			Logger(__FILE__, __FUNCTION__).unimplemented(TypeName<DRAIN_TREE_NAME>::str(),
					": node data exists but is not swapped");
		}
	}


	/// "Default implementation" of key conversion – the identity mapping.
	/*
	 *  As an option, child nodes can be addressed using keys which are not of key_y type, but can be converted to such.
	 */
	static inline
	const key_t & getKey(const key_t & key){
		return key;
	}

	/// Conversion of char array to key type (which is never a char array).
	// NOTE: char * should not be directed to getKey! (But more to inst std::string(key)
	// Return to temp?
	static inline
	key_t getKey(const char * key){
		return key_t(key);
	}

	/// Mapping of keys of external type - for example an enumerated type - to native \c key_t type.
	/*
	 * As an option, child nodes can be addressed using keys which are not of key_y type, but can be converted to such.
	 * Note that this version returns a constant reference.
	 */
	template <typename K>
	static
	const key_t & getKey(const K & key); // left undefined!


protected:

	container_t children;

	static
	const tree_t emptyNode;

	virtual
	tree_t & retrieveChild(const key_t & key){

		if (key.empty())
			return *this;

		// ! if (EXCLUSIVE) this->clearData();

		#ifdef DRAIN_TREE_ORDERED
		// Old policy restored; keys must implement empty(), an empty key is indentified to the current node.

		// return children[key];
		iterator it = children.find(key);
		if (it != children.end()){
			return it->second;
		}
		else {
			tree_t & child = children.insert(children.begin(), pair_t(key, tree_t()))->second;
			initChild(child);
			return child;
			//
			// return children.insert(children.begin(), pair_t(key, tree_t()))->second;
		}

		#else

		for (auto & entry: children){
			if (entry.first == key){
				return entry.second;
			}
		}
		// if (EXCLUSIVE)	this->clearData();
		children.push_back(pair_t(key, tree_t()));
		tree_t & child = children.back().second; //children.insert(children.begin(), pair_t(key, tree_t()))->second;
		initChild(child);
		return child;
		// return children.back().second;

		#endif
	};


	virtual
	const tree_t & retrieveChild(const key_t & key) const {

		if (key.empty())
			return *this;

		#ifdef DRAIN_TREE_ORDERED
		const const_iterator it = children.find(key);
		if (it != children.end()){
			return it->second;
		}
		#else  // traverse
		for (const auto & entry: children){
			if (entry.first == key){
				return entry.second;
			}
		}
		#endif

		return getEmpty();
	};


	/// Checks if there is a node with a given path name.
	/** Could be called hasDescendant; hence is like hasChild() but calls children recursively.
	 *
	 *  \param eit - end()
	 */
	bool hasPath(typename path_t::const_iterator it, typename path_t::const_iterator eit) const {

		if (it == eit) // empty path
			return true;

		const typename path_t::elem_t elem = *it;

		if (elem.empty())
			return hasPath(++it, eit);
		else if (!hasChild(elem))
			return false;

		return this->operator [](elem).hasPath(++it, eit);

	}

	/// Returns a descendant. Creates one, if not present
	/**
	 */
	inline
	tree_t & get(typename path_t::const_iterator it, typename path_t::const_iterator eit) {

		// Path empty => self-reference
		if (it == eit)
			return *this;

		// Path element is empty => proceed to next element
		if (it->empty())
			return get(++it, eit);

		tree_t & child = operator[](*it);
		return child.get(++it, eit);

	}



	/// Given the descendant pointed to by a given path segment.
	/**
	 *  \return – descendant node, or the node itself if the path is empty.
	 */
	inline
	const tree_t & get(typename path_t::const_iterator it, typename path_t::const_iterator eit) const {

		// Path empty => self-reference
		if (eit == it) // order, 2023/04
			return *this;

		// Path element is empty => skip it (proceed to next element)
		if (it->empty())
			return get(++it, eit);

		// NEW ~faulty? data1/data1/data1/...

		if (hasChild(*it)){
			//return retrieveChild(*it); <- ADD <- .get(++it, eit); ?
			return retrieveChild(*it).get(++it, eit);
		}
		else {
			return getEmpty();
		}

		// OLD (limited to map container, reconsider NEW, above!)
		/*
		typename tree_t::const_iterator child_it = this->children.find(*it);
		if (child_it == this->children.end())
			return getEmpty();
		else
			return child_it->second.get(++it, eit);
		*/

		/*
		if (!hasChild(*it))
			return getEmpty();
		const tree_t & child = operator[](*it); // use find? Or better, direct child[key]
		//const tree_t & child = this->children[*it]; // use find? Or better, direct child[key] 2023/04

		return child.get(++it, eit);
		*/
	}



};

template <class T, bool EXCLUSIVE, class P>
const DRAIN_TREE_NAME<T,EXCLUSIVE, P> DRAIN_TREE_NAME<T,EXCLUSIVE,P>::emptyNode;

template <class T, bool EXCLUSIVE, class P>
void DRAIN_TREE_NAME<T,EXCLUSIVE, P>::generateKey(const DRAIN_TREE_NAME<T,EXCLUSIVE, P> & tree, typename P::elem_t & key){
	std::stringstream k; // ("elem");
	k << "elem"; // number with 4 digits overwrites this?
	k.width(4);  // consider static member prefix
	k.fill('0');
	k << tree.getChildren().size();
	// Also derived classes require this assignment
	//key.assign(k.str());
	key = k.str();
}

#define DRAIN_TREE_NODE_SWAP(tree_t) template <> inline void tree_t::swapData(tree_t::node_data_t & node){ data.swap(node); }



// @certified
template <class T, bool EXCLUSIVE, class P>
struct TypeName<DRAIN_TREE_NAME<T,EXCLUSIVE, P> > {

	typedef DRAIN_TREE_NAME<T,EXCLUSIVE, P> tree_t;

    static
	const std::string & str(){

    	static const std::string name = drain::StringBuilder<>(
    			tree_t::isOrdered()?"Ordered":"Unordered",
    					tree_t::isMultiple()?"Multi":"","Tree",
    							tree_t::isExclusive()?"(Exclusive)":"",
    									'<', TypeName<typename tree_t::node_data_t>::str(), '>'); // recursion...
    											//'<', drain::Type::call<drain::simpleName>(typeid(typename tree_t::node_data_t)), '>');
    	return name;
    }

};


/*
template<class T, bool EXCLUSIVE, class P>
void OrderedTree<T,EXCLUSIVE,P>::swapData(node_data_t &node) {
	if (!(dataEmpty() && node.empty())) {
		Logger(__FILE__, __FUNCTION__).unimplemented(TypeName<OrderedTree<T,EXCLUSIVE,P> >::str(),
				": node data exists but is not swapped");
	}
}
*/

} // drain::


