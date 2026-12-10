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


int main(int argc, char **argv){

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


