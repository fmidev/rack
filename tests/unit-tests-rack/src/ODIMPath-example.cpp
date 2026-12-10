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

/**
REQUIRE: rack/{drain/util/{Log,String,Flags,TextReader},data/ODIMPath{,Matcher}}.cpp
// plus -I. -Idrain rack/examples/ODIMPath-example.cpp rack/{drain/util/{Log,String},data/ODIMPath}.cpp -o ODIMPath-example
g++ -I. -Idrain rack/examples/ODIMPath-example.cpp rack/{drain/util/{Log,String,Flags,TextReader},data/ODIMPath{,Matcher}}.cpp -o ODIMPath-example

 */

#include <cstring>
#include <iostream>
#include <sstream>

#include <drain/Log.h>
#include <drain/util/Test.h>

#include "data/ODIMPath.h"
#include "data/ODIMPathMatcher.h"

using namespace rack;

template <class T>
std::string str(const T & x){
	std::stringstream sstr;
	sstr << x;
	return sstr.str();
}

/// Checks ODIM path elements, paths and path matchers
void run_tests(){

	typedef ODIMPathElem Elem;

	// Elements: group and index
	{
		Elem e("dataset12");
		DRAIN_TEST("elem: group of 'dataset12'", expectEqual, e.group, Elem::DATASET);
		DRAIN_TEST("elem: index of 'dataset12'", expectEqual, e.index, 12);
		DRAIN_TEST("elem: output", expectEqual, str(e), "dataset12");
		DRAIN_TEST("elem: dataset is indexed", expectTrue, Elem::isIndexed(e.group));
	}
	DRAIN_TEST("elem: data3", expectEqual, Elem("data3").group, Elem::DATA);
	DRAIN_TEST("elem: data3 index", expectEqual, Elem("data3").index, 3);
	DRAIN_TEST("elem: 'data' is array", expectEqual, Elem("data").group, Elem::ARRAY);
	DRAIN_TEST("elem: quality3", expectEqual, Elem("quality3").group, Elem::QUALITY);
	DRAIN_TEST("elem: quality3 index", expectEqual, Elem("quality3").index, 3);
	DRAIN_TEST("elem: what", expectEqual, Elem("what").group, Elem::WHAT);
	DRAIN_TEST("elem: where", expectEqual, Elem("where").group, Elem::WHERE);
	DRAIN_TEST("elem: how", expectEqual, Elem("how").group, Elem::HOW);
	DRAIN_TEST("elem: what is not indexed", expectFalse, Elem::isIndexed(Elem::WHAT));
	DRAIN_TEST("elem: user defined", expectEqual, Elem("foo").group, Elem::OTHER);
	DRAIN_TEST("elem: user defined, output", expectEqual, str(Elem("foo")), "foo");
	DRAIN_TEST("elem: empty is root", expectTrue, Elem("").isRoot());
	DRAIN_TEST("elem: default is root", expectTrue, Elem().isRoot());
	DRAIN_TEST("elem: equality", expectTrue, Elem("dataset2") == Elem("dataset2"));
	DRAIN_TEST("elem: inequality", expectTrue, Elem("dataset2") != Elem("dataset3"));
	DRAIN_TEST("elem: order by index", expectTrue, Elem("dataset1") < Elem("dataset2"));
	DRAIN_TEST("elem: set(group, index)", expectEqual, str((Elem(Elem::DATA, 7))), "data7");

	// Paths
	{
		ODIMPath path;
		DRAIN_TEST("path: initially empty", expectTrue, path.empty());
		DRAIN_TEST("path: initial size", expectEqual, path.size(), 0);
		DRAIN_TEST("path: empty, output", expectEqual, str(path), "");

		path = ODIMPath("/dataset1/data2/quality21/data");
		DRAIN_TEST("path: size", expectEqual, path.size(), 5);
		DRAIN_TEST("path: output", expectEqual, str(path), "/dataset1/data2/quality21/data");
		DRAIN_TEST("path: leading root", expectTrue, path.front().isRoot());
		DRAIN_TEST("path: last element", expectEqual, str(path.back()), "data");
		DRAIN_TEST("path: last element is array", expectEqual, path.back().group, Elem::ARRAY);
		DRAIN_TEST("path: second element", expectEqual, str(*(++path.begin())), "dataset1");

		path.pop_back();
		DRAIN_TEST("path: pop_back", expectEqual, str(path), "/dataset1/data2/quality21");
		path.push_back(Elem("what"));
		DRAIN_TEST("path: push_back", expectEqual, str(path), "/dataset1/data2/quality21/what");

		ODIMPath copy(path);
		DRAIN_TEST("path: copy", expectEqual, str(copy), str(path));
		copy.pop_back();
		DRAIN_TEST("path: copy is independent", expectEqual, copy.size() + 1, path.size());
	}

	{
		ODIMPath relative("dataset1/data1");
		DRAIN_TEST("relative path: size", expectEqual, relative.size(), 2);
		DRAIN_TEST("relative path: no root", expectFalse, relative.front().isRoot());
		relative.appendElem(Elem::WHAT);
		DRAIN_TEST("relative path: appendElem", expectEqual, str(relative), "dataset1/data1/what");
	}

	// Matchers
	{
		ODIMPathMatcher m;
		m.set("dataset1:3/data2");
		DRAIN_TEST("matcher: output", expectEqual, str(m), "dataset1:3/data2");
		DRAIN_TEST("matcher: index range is not literal", expectFalse, m.isLiteral());
		DRAIN_TEST("matcher: lower limit of index range", expectTrue, m.match(ODIMPath("/dataset1/data2")));
		DRAIN_TEST("matcher: inside index range", expectTrue, m.match(ODIMPath("/dataset2/data2")));
		DRAIN_TEST("matcher: upper limit of index range", expectTrue, m.match(ODIMPath("/dataset3/data2")));
		DRAIN_TEST("matcher: beyond index range", expectFalse, m.match(ODIMPath("/dataset4/data2")));
		DRAIN_TEST("matcher: wrong second element", expectFalse, m.match(ODIMPath("/dataset1/data1")));
		DRAIN_TEST("matcher: relative matcher matches the tail only", expectFalse, m.match(ODIMPath("/dataset2/data2/what")));
		DRAIN_TEST("matcher: matchHead, leading part", expectTrue, m.matchHead(ODIMPath("/dataset2/data2/what")));
		DRAIN_TEST("matcher: matchTail, trailing part", expectTrue, m.matchTail(ODIMPath("/dataset2/data2")));
		DRAIN_TEST("matcher: matchElem, in range", expectTrue, m.matchElem(Elem("dataset2")));
		DRAIN_TEST("matcher: matchElem, out of range", expectFalse, m.matchElem(Elem("dataset5")));
		DRAIN_TEST("matcher: matchElem, group not in matcher, default", expectTrue, m.matchElem(Elem("what"), true));
	}

	{
		ODIMPathMatcher m("data2/what");
		DRAIN_TEST("tail matcher: match", expectTrue, m.match(ODIMPath("/dataset1/data2/what")));
		DRAIN_TEST("tail matcher: no match", expectFalse, m.match(ODIMPath("/dataset1/data2/how")));
	}

	{
		ODIMPathMatcher m("/dataset1");
		DRAIN_TEST("head matcher: literal", expectTrue, m.isLiteral());
		DRAIN_TEST("head matcher: match", expectTrue, m.match(ODIMPath("/dataset1/data2")));
		DRAIN_TEST("head matcher: no match", expectFalse, m.match(ODIMPath("/dataset2/data2")));
		ODIMPath path;
		m.extractPath(path);
		DRAIN_TEST("head matcher: extractPath", expectEqual, str(path), "/dataset1");
	}
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	std::cout << "ODIM path elements, paths and path matchers\n\n";
	std::cout << "Usage:   " << argv[0] << " test\n";
	std::cout << "         " << argv[0] << " <path> [<path matcher>]\n";
	std::cout << "Example: " << argv[0] << " /dataset1/data2/quality21/data dataset1:3/data2\n\n";

	if (argc >= 2){
		ODIMPath path(argv[1]);
		std::cout << "path:    '" << path << "' (" << path.size() << " elements)\n";
		for (const ODIMPathElem & e : path){
			std::cout << "\t'" << e << "'\tgroup=" << e.group << " index=" << e.index << '\n';
		}
		if (argc >= 3){
			ODIMPathMatcher matcher(argv[2]);
			std::cout << "matcher: '" << matcher << "'\n";
			std::cout << (matcher.match(path) ? "match" : "no match") << '\n';
		}
	}
	else {
		const ODIMPathElem::dict_t & dict = ODIMPathElem::getDictionary();
		std::cout << "Types:\n";
		for (ODIMPathElem::dict_t::const_iterator it = dict.begin(); it != dict.end(); ++it){
			std::cout << '\t' << it->first << "\t= " << (int)it->second;
			if (ODIMPathElem::isIndexed(it->second))
				std::cout << "[]";
			std::cout << '\n';
		}
	}

	return 0;
}
