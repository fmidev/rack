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

 REQUIRE: drain/{Log,Sprinter,StringTools,TextStyleVT100}.cpp

 pikamake.sh drain/examples/Path-example.cpp
 # g ++ -I. drain/examples/Path-example.cpp drain/util/String.cpp -o Path-example

 See also rack/examples
 */
#include <ios>
#include <sstream>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <algorithm>
#include <cassert>


#include <cstring>


#include <drain/Log.h>
#include <drain/Type.h>
#include <drain/util/Path.h>
#include <drain/util/Test.h>


namespace drain {

/*
// template <class T,char SEP='/', bool ALEAD=true, bool AREPEAT=false, bool ATRAIL=true>
template <class T,char SEP, bool ALEAD, bool AREPEAT, bool ATRAIL>
struct TypeName<Path<T,SEP, ALEAD, AREPEAT, ATRAIL> > {

	//typedef Path<T,SEP, ALEAD, AREPEAT, ATRAIL> path_t;

    static
	const std::string & str(){

    	static const std::string name = drain::StringBuilder<>(
    			"Path<", TypeName<T>::str(), ">[", SEP?SEP:'?', "](", ALEAD, AREPEAT, ATRAIL, ')');
    											//'<', drain::Type::call<drain::simpleName>(typeid(typename tree_t::node_data_t)), '>');
    	return name;
    }

};
*/

}


void run_tests(){

	typedef drain::Path<std::string,'/',true,true,true> path_t;

	const std::string dir = "/usr/local/lib/drain";
	const std::string filename = "libdrain.a";
	path_t p;

	DRAIN_TEST("empty path: str", expectEqual, p.str(), "");
	DRAIN_TEST("empty path has no root", expectFalse, p.hasRoot());

	p.set(dir);
	DRAIN_TEST("assign", expectEqual, p.str(), dir);
	DRAIN_TEST("assign: size (root is an empty element)", expectEqual, p.size(), 5);

	p.clear();
	DRAIN_TEST("clear", expectEqual, p.str(), "");

	p.append(dir);
	DRAIN_TEST("append to empty", expectEqual, p.str(), dir);
	DRAIN_TEST("recognize root", expectTrue, p.hasRoot());
	DRAIN_TEST("root as empty head element", expectEqual, p.front(), "");
	DRAIN_TEST("tail", expectEqual, p.back(), "drain");

	p.pop_front();
	DRAIN_TEST("strip root: head", expectEqual, p.front(), "usr");
	DRAIN_TEST("root missing", expectFalse, p.hasRoot());
	p.ensureRoot();
	DRAIN_TEST("root added back", expectTrue, p.hasRoot());
	DRAIN_TEST("root added back: str", expectEqual, p.str(), dir);

	p.append(p.separator.character);
	DRAIN_TEST("append trailing separator", expectEqual, p.str(), dir + p.separator.character);

	p.append(p.separator.character);
	p.append(p.separator.character);
	p.trimTail(false);
	DRAIN_TEST("trimTail: all separators except one removed", expectEqual, p.str(), dir);

	p.append(filename);
	DRAIN_TEST("append filename", expectEqual, p.str(), dir + p.separator.character + filename);

	// Variants of the demo main
	const std::string pathStr = dir + '/' + filename;
	path_t path;
	path.set(pathStr);
	DRAIN_TEST("set: size", expectEqual, path.size(), 6);
	path.append("one", "two", "three");
	DRAIN_TEST("append several", expectEqual, path.str(), pathStr + "/one/two/three");

	path_t path2;
	path2 = pathStr;
	DRAIN_TEST("assign string", expectEqual, path2.str(), pathStr);

	path.set(pathStr);
	path.trimTail();
	DRAIN_TEST("trimTail (some)", expectEqual, path.str(), pathStr);
	path.set(pathStr + "///");
	path.trimTail(true);
	DRAIN_TEST("trimTail (full)", expectEqual, path.str(), pathStr);

	path.set(pathStr);
	path2.clear();
	path2.splice(path2.end(), path, --path.end());
	DRAIN_TEST("splice: remaining", expectEqual, path.str(), dir);
	DRAIN_TEST("splice: moved", expectEqual, path2.str(), filename);
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	drain::Log & log = drain::getLog();
	log.setVerbosity(6);

	drain::Logger mout(__FILE__);

	std::string pathStr = "/usr/local/lib/drain/libdrain.a";

	//typedef drain::Path<std::string> path_t;
	// DEFAULT: typedef drain::Path<std::string,'/',true,true,true> path_t;
	typedef drain::Path<std::string,'/',true,true,true> path_t;

	//typedef drain::Path<std::string> path_loose_t;

	/*
	path_t koe("eka");
	path_t toka("eka", "vika");
	path_t koe1(std::string("eka"));
	path_t koe2("mikä", std::string("eka"));
	path_t koe3(std::string("eka"), "outo");
	*/

	path_t path; //(std::string(pathStr)); //("separator");

	switch (argc){
	case 4:
		path.set(argv[1], argv[2], argv[3]);
		//path.separator.character = argv[2][0];
		mout.special(path);
		// no break
	case 2:
		pathStr = argv[1];

		break;
	default:
#ifndef __NODEBUG__
		run_tests();
#endif
		std::cout << "Usage: "  << argv[0] << " path  [separator]\n";
		std::cout << "Example: "<< argv[0] << " \"" << pathStr << "\" '" << path.separator << "'\n";
		return 0;
	}

	mout.note("path str: '", pathStr);

	path.set(pathStr);
	mout.ok("path obj: '", path, "' (", path.size(), " elements)");

	path.append("one", "two", "three");
	mout.ok("path append: '", path, "' (", path.size(), " elements)");

	path.debug(std::cout);

	path_t path2;	//path2.separator.fill(false);
	path2 = pathStr;
	mout.ok("path2: '", path2, "' (", path2.size(), " elements)");

	path.set(pathStr);
	path.simplifyHead();
	mout.ok("simplifyHead: ", pathStr, " -> ", path);

	path.set(pathStr);
	path.simplifyTail();
	mout.ok("simplifyTail: ", pathStr, " -> ", path);


	path.set(pathStr);
	path.trimHead();
	mout.ok("strip head (some): ", pathStr, " -> ", path);

	path.set(pathStr);
	path.trimHead(true);
	mout.ok("strip head (full): ", pathStr, " -> ", path);

	path.set(pathStr);
	path.trimTail();
	mout.ok("strip tail (some): ", pathStr, " -> ", path);

	path.set(pathStr);
	path.trimTail(true);
	mout.ok("strip tail (full): ", pathStr, " -> ", path);

	path.set(pathStr);
	//path.removeTrailing();
	//mout.ok("removeTrailing: ", pathStr, " -> ", path);

	/*
	for (Path::const_iterator it = path.begin(); it != path.end(); ++it){
		std::cout << '\t' << *it  << '\n';
	}
	std::cout << "stl::copy() to stdout\n";
	std::copy(path.begin(), path.end(), std::ostream_iterator<path_t::value_type>(std::cout, ", "));
	std::cout << "\n";
	*/

	// std::cout << "stl::copy() to stdout\n";
	// Path::reverse_iterator it = path.rend();
	// std::copy(path.begin(), path.rbegin(), std::ostream_iterator<Path::value_type>(std::cout, ", "));
	// std::cout << "\n";


	if (path.empty()){
		mout.warn() << "empty path, skipping remaining tests" << mout.endl;
		return 1;
	}

	path2.clear();
	path2.splice(path2.end(), path, --path.end());
	//path2.pop_back();
	//std::copy(path2.begin(), path2.end(), std::ostream_iterator<Path::value_type>(std::cout, ", "));
	mout.ok("splice ", path, " + ", path2 );
	/*
	std::cout << path << '\n';
	std::cout << path.segment() << '\n';
	std::cout << path.parent() << '\n';
	std::cout << path.child() << '\n';
	std::cout << path.child().child() << '\n';
	std::cout << path.child().parent() << '\n';
	std::cout << path.parent().child() << '\n';

	PathElement e1("foo");
	PathElement e2(string("bar"));
	path.push_back(e1);
	cout << path << '\n';
	path.push_back(e2);
	path.push_back("dir");
	cout << path << '\n';

	string indent;
	for (PathList::const_iterator it = path.begin(); it != path.end(); ++it){
	  cout << indent << *it << '/' << '\n';
	  indent += "  ";
	}
	*/

	return 0;
}

