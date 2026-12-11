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

REQUIRE: drain/{Log,RegExp,Sprinter,StringTools,TextStyleVT100}.cpp

pikamake.sh drain/examples/Tree-example.cpp

 g ++ -I. drain/examples/Tree-example.cpp drain/util/String.cpp -o Tree-example

 */
#include <stdlib.h>
#include <iostream>

#include <drain/TypeUtils.h>
#include <drain/util/TreeOrdered.h>
#include <drain/util/TreeUnordered.h>
#include <drain/util/Test.h>
#include <cstring>

template <class T>
static
void dataDumperTest(const T & data, std::ostream &ostr){
	ostr << '!' << data << '?';
}

template <class TREE>
void test(std::stringstream & sstr, const std::string & comment = ""){ // const std::string & title,

	sstr.str("");

	TREE html;
	TREE & head = html.addChild("head");
	head.addChild("title") = "Example";

	TREE & body =  html.addChild("body");
	TREE & h1   =  body.addChild("h1");
	h1 = "Introduction";
	h1.addChild("p") = "Hello!";
	TREE & h2   =  body.addChild("h1");
	h2 = "Discussion";
	h2.addChild("p") = "Conclusion...";
	h2.addChild("p") = "Acknowlegdements...";
	h2.addChild("b") = "Goodbye!";
	body.addChild("div") = "A footnote: ...";

	//html.data = typeid(TREE).name(); // drain::Type::call<drain::simpleName>(typeid(drain::TreeUtils)); // typeid(TREE).name();
	if (comment.empty())
		html.data = drain::TypeName<TREE>::str(); // drain::Type::call<drain::simpleName>(typeid(drain::TreeUtils)); // typeid(TREE).name();
	else
		html.data = drain::TypeName<TREE>::str() + " – " + comment;
	// drain::TreeUtils::dump(html, sstr, nullptr); // true
	//drain::TreeUtils::dump(html, std::cout, dataDumper); // true
	drain::TreeUtils::dump(html, sstr); //dataDumper); // true
	sstr.put('\n');

	std::cout << sstr.str() << '\n';


}


/// Builds the example tree and returns its dump.
template <class TREE>
std::string dumpExample(){

	TREE html;
	TREE & head = html.addChild("head");
	head.addChild("title") = "Example";
	TREE & body =  html.addChild("body");
	TREE & h1   =  body.addChild("h1");
	h1 = "Introduction";
	h1.addChild("p") = "Hello!";
	TREE & h2   =  body.addChild("h1");
	h2 = "Discussion";
	h2.addChild("p") = "Conclusion...";
	h2.addChild("p") = "Acknowlegdements...";
	h2.addChild("b") = "Goodbye!";
	body.addChild("div") = "A footnote: ...";

	std::stringstream sstr;
	drain::TreeUtils::dump(html, sstr);
	return sstr.str();
}

/// Adding, counting, finding and erasing children with duplicate keys.
template <class TREE>
void testMultipleKeys(const std::string & name, bool MULTI){
	typedef typename TREE::path_t path_t;

	TREE t;
	t.addChild("a") = "first";
	t.addChild("b") = "other";
	t.addChild("a") = "second";
	const int expected = MULTI ? 2 : 1;
	DRAIN_TEST(name + ": children with key 'a'", expectEqual, t.hasChildren("a"), expected);
	DRAIN_TEST(name + ": children with key 'b'", expectEqual, t.hasChildren("b"), 1);
	DRAIN_TEST(name + ": children with key 'x'", expectEqual, t.hasChildren("x"), 0);
	DRAIN_TEST(name + ": total children", expectEqual, t.getChildren().size(), 1 + expected);
	DRAIN_TEST(name + ": hasChild", expectTrue, t.hasChild("a"));
	// the first child of the key is returned by []
	DRAIN_TEST(name + ": [a] data", expectEqual, t["a"].data, MULTI ? "first" : "second");

	// Erasing removes all the children with the key
	t.erase(path_t("a"));
	DRAIN_TEST(name + ": erased all 'a'", expectEqual, t.hasChildren("a"), 0);
	DRAIN_TEST(name + ": other kept", expectEqual, t.hasChildren("b"), 1);

	// A deeper path
	TREE u;
	u.addChild("x").addChild("k") = "1";
	u["x"].addChild("k") = "2";
	u["x"].addChild("m") = "3";
	u.erase(path_t("x/k"));
	DRAIN_TEST(name + ": deep erase, all 'k'", expectEqual, u["x"].hasChildren("k"), 0);
	DRAIN_TEST(name + ": deep erase, sibling kept", expectEqual, u["x"].hasChildren("m"), 1);

	// swap() exchanges the children; swapData() (formerly never compilable) is instantiated here
	{
		TREE w1, w2;
		w1.addChild("only1");
		w2.addChild("only2");
		w1.swap(w2);
		DRAIN_TEST(name + ": swap: children exchanged", expectTrue, w1.hasChild("only2") && w2.hasChild("only1"));
	}

	// prependChild: first position in unordered trees
	TREE v;
	v.addChild("p");
	v.prependChild("q");
	DRAIN_TEST(name + ": prepended child exists", expectEqual, v.hasChildren("q"), 1);
	v.prependChild("q");
	DRAIN_TEST(name + ": prepend existing key", expectEqual, v.hasChildren("q"), expected);
}

void run_tests(){

	testMultipleKeys<drain::UnorderedMultiTree<std::string,false> >("UnorderedMultiTree", true);
	testMultipleKeys<drain::UnorderedTree<std::string,false> >("UnorderedTree", false);
	testMultipleKeys<drain::OrderedMultiTree<std::string,false> >("OrderedMultiTree", true);
	testMultipleKeys<drain::OrderedTree<std::string,false> >("OrderedTree", false);

	const std::string um  = dumpExample<drain::UnorderedMultiTree<std::string,false> >();
	const std::string u   = dumpExample<drain::UnorderedTree<std::string,false> >();
	const std::string om  = dumpExample<drain::OrderedMultiTree<std::string,false> >();
	const std::string o   = dumpExample<drain::OrderedTree<std::string,false> >();
	const std::string umj = dumpExample<drain::UnorderedMultiTree<std::string,true> >();
	const std::string uj  = dumpExample<drain::UnorderedTree<std::string,true> >();
	const std::string omj = dumpExample<drain::OrderedMultiTree<std::string,true> >();
	const std::string oj  = dumpExample<drain::OrderedTree<std::string,true> >();

	const auto count = [](const std::string & str, const std::string & sub){
		size_t n = 0;
		for (size_t pos = str.find(sub); pos != std::string::npos; pos = str.find(sub, pos + sub.length())){
			++n;
		}
		return n;
	};

	// Unordered multi tree: insertion order and duplicate keys are retained (HTML-like)
	DRAIN_TEST("UnorderedMultiTree: h1 twice", expectEqual, count(um, "h1 "), 2);
	DRAIN_TEST("UnorderedMultiTree: p three times", expectEqual, count(um, "──p "), 3);
	DRAIN_TEST("UnorderedMultiTree: order head < body", expectTrue, um.find("head") < um.find("body"));
	DRAIN_TEST("UnorderedMultiTree: order title < div", expectTrue, um.find("title") < um.find("div"));
	DRAIN_TEST("UnorderedMultiTree: node data", expectTrue, um.find("──h1 Introduction") != std::string::npos);

	// Unique keys: later assignments of the same key replace the earlier ones; the dump keeps insertion order
	DRAIN_TEST("UnorderedTree: h1 once", expectEqual, count(u, "h1 "), 1);
	DRAIN_TEST("UnorderedTree: later data kept", expectTrue, u.find("h1 Discussion") != std::string::npos);
	DRAIN_TEST("UnorderedTree: earlier data replaced", expectEqual, u.find("Introduction"), std::string::npos);
	DRAIN_TEST("UnorderedTree: p once", expectEqual, count(u, "──p "), 1);
	DRAIN_TEST("UnorderedTree: order head < body", expectTrue, u.find("head") < u.find("body"));

	// Ordered trees: alphabetical order of keys
	DRAIN_TEST("OrderedTree: order body < head", expectTrue, o.find("body") < o.find("head"));
	DRAIN_TEST("OrderedTree: order b < p", expectTrue, o.find("──b ") < o.find("──p "));
	DRAIN_TEST("OrderedTree: order div < h1", expectTrue, o.find("div") < o.find("h1"));
	// REVISED: OrderedMultiTree retains duplicate keys (earlier it behaved like OrderedTree)
	DRAIN_TEST("OrderedMultiTree: h1 twice", expectEqual, count(om, "h1 "), 2);
	DRAIN_TEST("OrderedMultiTree: p three times", expectEqual, count(om, "──p "), 3);
	DRAIN_TEST("OrderedMultiTree: differs from OrderedTree", expectTrue, om != o);
	DRAIN_TEST("OrderedMultiTree: order body < head", expectTrue, om.find("body") < om.find("head"));

	// JSON-like (second template argument true): a node has either data or children, so data of a parent is not printed
	DRAIN_TEST("JSON-like multi: h1 twice", expectEqual, count(umj, "h1"), 2);
	DRAIN_TEST("JSON-like multi: parent data not shown", expectEqual, umj.find("Introduction"), std::string::npos);
	DRAIN_TEST("JSON-like multi: leaf data shown", expectTrue, umj.find("──title Example") != std::string::npos);
	DRAIN_TEST("JSON-like unique: h1 once", expectEqual, count(uj, "h1"), 1);
	DRAIN_TEST("JSON-like ordered multi: h1 twice", expectEqual, count(omj, "h1"), 2);
	DRAIN_TEST("JSON-like ordered: order body < head", expectTrue, oj.find("body") < oj.find("head"));

	// Paths
	typedef drain::UnorderedTree<std::string> tree_t;
	typedef tree_t::path_t path_t;
	tree_t t;
	t("arto/laponen") = "12.21";
	t("arto/mäki");
	t("arto/lava") = "212";
	DRAIN_TEST("path: hasPath", expectTrue, t.hasPath(path_t("arto/laponen")));
	DRAIN_TEST("path: no such path", expectFalse, t.hasPath(path_t("arto/nobody")));
	DRAIN_TEST("path: data", expectEqual, t("arto/laponen").data, "12.21");
	DRAIN_TEST("path: intermediate nodes created", expectTrue, t.hasChild("arto"));

	{
		typedef std::list<path_t> pathlist_t;
		pathlist_t paths;
		drain::TreeUtils::getPaths(t, paths);
		std::stringstream sstr;
		for (const path_t & path: paths){
			sstr << path << ';';
		}
		DRAIN_TEST("getPaths", expectEqual, sstr.str(), "arto;arto/laponen;arto/mäki;arto/lava;");
	}

	// REVISED: Tree::erase() of the unordered tree used to search the key from the children of *this* instead of
	// those of the parent node, hence erasing a descendant deeper than the first level did nothing (and, if the leaf key
	// equalled a first-level key, an iterator of the wrong container was used: undefined behaviour).
	t.erase(path_t("arto/lava"));
	DRAIN_TEST("erase deep path: removed", expectFalse, t.hasPath(path_t("arto/lava")));
	DRAIN_TEST("erase deep path: sibling kept", expectTrue, t.hasPath(path_t("arto/laponen")));
	DRAIN_TEST("erase deep path: parent kept", expectTrue, t.hasPath(path_t("arto")));

	t.erase(path_t("arto"));
	DRAIN_TEST("erase first level: removed", expectFalse, t.hasChild("arto"));
	DRAIN_TEST("erase first level: subtree removed", expectFalse, t.hasPath(path_t("arto/laponen")));
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	typedef typename drain::UnorderedTree<std::string>::path_t path_t;
	path_t path;

	// typedef drain::UnorderedMultiTree<std::string,false> html_tree;
	// typedef typename html_tree::tree_t html_base;

	std::stringstream sstr;

	test<drain::UnorderedMultiTree<std::string,false> >(sstr, "HTML-like: attributes and nesting groups (tags)");
	test<drain::UnorderedTree<std::string,false> >(sstr, "...now unique child keys, hence excluding data");

	test<drain::OrderedMultiTree<std::string,false> >(sstr, "...in alphabetical order, hence spoiling HTML structure");
	test<drain::OrderedTree<std::string,false> >(sstr);

	test<drain::UnorderedMultiTree<std::string,true> >(sstr, "JSON-like: either attributes or groups");
	test<drain::UnorderedTree<std::string,true> >(sstr);

	test<drain::OrderedMultiTree<std::string,true> >(sstr, "JSON-like; ordering may be desired in application");
	test<drain::OrderedTree<std::string,true> >(sstr);

	/*
	html_tree html;
	html_base & head  =  html.addChild("head");
	head.addChild("title") = "Example";
	html_base & body =  html.addChild("body");
	html_base & h1   =  body.addChild("h1");
	h1 = "Introduction";
	h1.addChild("p") = "Hello!";
	html_base & h2   =  body.addChild("h1");
	h2 = "Discussion";
	h2.addChild("p") = "Conclusion...";
	h2.addChild("p") = "Acknowlegdements...";
	h2.addChild("b") = "Goodbye!";
	body.addChild("div") = "A footnote: ...";


	drain::TreeUtils::dump(html, std::cout, true);
	std::cout.put('\n');

	//typedef drain::UnorderedTree<std::string,true,true> json_tree;
	typedef drain::UnorderedTree<std::string,true> json_tree;
	json_tree json;
	json.data = "JSON-like tree";
	drain::TreeUtils::deepCopy(html, json);
	drain::TreeUtils::dump(json, std::cout, true);
	std::cout.put('\n');

	typedef drain::OrderedTree<std::string,false> ord_unique_tree;

	ord_unique_tree tree;
	drain::TreeUtils::deepCopy(html, tree);
	drain::TreeUtils::dump(tree, std::cout, true);
	std::cout.put('\n');

	typedef drain::OrderedTree<std::string,false> ord_multi_tree;

	ord_multi_tree omtree;
	drain::TreeUtils::deepCopy(html, omtree);
	omtree["body"].addChild("test") = "eka";
	omtree["body"].addChild("test") = "toka";
	drain::TreeUtils::dump(omtree, std::cout, true);
	std::cout.put('\n');
	*/

	/*
	//string value = "value";
	//string path = "path";
	//t.data = 0;

	drain::TreeUtils::dumpContents(t);
	t(path) = "TOP";
	path.appendElem("/");
	drain::TreeUtils::dumpContents(t);


	std::cout << '"' << path << '"' << std::endl;
	path = "/opt/bin/c";
	std::cout << path << std::endl;

	t(path) = "123";

	t["usr"] = "A";
	t["usr"]["bin"]           = "B2";
	t["var"]["opt"]           = "C3";
	t("usr/bin/test")["new"]  = "2l";

	drain::TreeUtils::dumpContents(t);

	//std::cout << t.hasKey(("3.3")) << '\n';

	//t(44) = "D4";
	drain::TreeUtils::dumpContents(t);

	//drain::TreeUtils::dumpContents(t("usr"));

	// t["1"].dumpContents(); does not work (desired feature)


	drain::OrderedTree<int> ord;
	drain::Tree<int> & ref = ord;

	ref = 1234;

	ref["first"] = 123;
	ref("second/sub") = 222;
	int i = ref("second/sub");

	std::cout << ref["first"].data << '\n';
	std::cout << ref["second"].data << '\n';
	std::cout << ref["second"]["sub"].data << '\n';

	//for (const TreeBase<int> & bas: ord){
	//for (const auto & tree: ord){
	for (const auto & entry: ord){
		std::cout << entry.first << ": " << entry.second.data << '\n';
	}

	drain::TreeUtils::dump(ord);

	// std::list<drain::Tree<int>::path_t> container;


	//drain::SuperTree<drain::UnorderedTreeCore<int> > uno;

	drain::UnorderedTree<int> unordTree;

	unordTree["test"] = 1;
	unordTree["test"] = 2;
	unordTree["test"] = 3;
	unordTree.addChild("test") = 4;

	//drain::UnorderedTree<int>::node_data_t;
	int x = unordTree["test"]; // could be string[...] oper

	for (auto & entry: unordTree){
		std::cout << entry.first << ": " << entry.second.data << '\n';
	}
	*/

	if (argc == 1){
		std::cerr << "Usage:\n\t" << argv[0] << " <path>=<value> <path2>=<value2> <path3>=<value3>\n";
		std::cerr << "Examples:\n";
		std::cerr << '\t' << argv[0] << " arto/laponen=12.21 arto/mäki arto/lava=212\n";
		//cerr << "Example: " << argv[0] << " '[a-zA-Z0-9]+'  'Hello, ${e} and ${pi}! My name is ${x}.'  e=world  x=test" << endl;
		return 1;
	}

	drain::UnorderedTree<std::string> t; //('.');

	std::string arg;

	std::string k;
	for (int i = 1; i < argc; ++i) {
		arg = argv[i];
		std::string v;
		size_t j = arg.find('=');
		if (j != std::string::npos){
			path = arg.substr(0,j);
			v = arg.substr(j+1);
		}
		else {
			path = arg;
		}
		//t[atoi(k.c_str())] = v;
		//t[tree_t::path_t::value_type(k)] = v;
		if (t.hasPath(path))
			std::cout << "Note: has already " << path << '\n';

		t(path) = v;
	}

	//drain::TreeUtils::erase(t, path);
	t.erase(path);

	typedef std::list<path_t> pathlist_t;
	pathlist_t paths;
	drain::TreeUtils::getPaths(t, paths);
	std::cout << "Paths created: " << '\n';
	for (typename pathlist_t::const_iterator it = paths.begin(); it != paths.end(); ++it){
		std::cout << '"' << *it << '"' << '\n';
	}

	std::cout << "Tree-wired dump: " << '\n';
	drain::TreeUtils::dump(t);

	std::cout << "Basic dump: " << '\n';
	drain::TreeUtils::dumpContents(t);



	std::cout << std::endl;

	return 0;
}


