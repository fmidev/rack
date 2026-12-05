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
 REQUIRE: drain/util/FilePath.cpp

 See also rack/examples
 */
#include <ios>
#include <sstream>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <algorithm>
#include <cstring>
#include <filesystem>

#include <unistd.h>

#include <drain/Log.h>
#include <drain/util/FilePath.h>
#include <drain/util/Test.h>

using namespace drain;

/// Splits a path string, and checks the parts and the string presentation (str()).
/**
 *  Note: a name without extension and trailing slash, like "rack", is a directory, not a file.
 */
void test_split(const std::string & s, const std::string & dir, const std::string & tail, const std::string & ext, const std::string & str){
	const FilePath p(s);
	DRAIN_TEST("FilePath('" + s + "'): dir",       expectEqual, p.dir.str(), dir);
	DRAIN_TEST("FilePath('" + s + "'): tail",      expectEqual, p.tail, tail);
	DRAIN_TEST("FilePath('" + s + "'): extension", expectEqual, p.extension, ext);
	DRAIN_TEST("FilePath('" + s + "'): string",    expectEqual, p.str(), str);
}


void run_tests(){

	// Splitting
	test_split("volume.h5",     "",           "volume",  "h5",  "volume.h5");
	test_split("dir/volume.h5", "dir",        "volume",  "h5",  "dir/volume.h5");
	test_split("/a/b/c.png",    "/a/b",       "c",       "png", "/a/b/c.png");
	test_split("../x/y.txt",    "../x",       "y",       "txt", "../x/y.txt");
	test_split("./a.txt",       ".",          "a",       "txt", "./a.txt");

	// Only the last period starts the extension
	test_split("/a/b/c.tar.gz", "/a/b",       "c.tar",   "gz",  "/a/b/c.tar.gz");

	// Hidden files have no extension
	test_split(".hidden",       "",           ".hidden", "",    ".hidden");
	test_split("dir/.hidden",   "dir",        ".hidden", "",    "dir/.hidden");

	// Directories: trailing slash, or no extension
	test_split("dir/",          "dir",        "",        "",    "dir/");
	test_split("rack",          "rack",       "",        "",    "rack/");
	test_split("/usr/local/rack", "/usr/local/rack", "", "",    "/usr/local/rack/");

	// Spaces are legal in file and directory names
	test_split("file name.png",  "",           "file name", "png", "file name.png");
	test_split("my dir/file.txt", "my dir",    "file",      "txt", "my dir/file.txt");
	test_split("/home/u/My Documents/x.h5", "/home/u/My Documents", "x", "h5", "/home/u/My Documents/x.h5");

	// Special names "." and ".." are not split, and must survive the round trip
	test_split(".",             "",           ".",       "",    ".");
	test_split("..",            "",           "..",      "",    "..");
	test_split("../",           "..",         "",        "",    "../");

	// Trailing period is kept (no extension); the name survives the round trip
	test_split("a.",            "",           "a.",      "",    "a.");
	test_split("dir/a.",        "dir",        "a.",      "",    "dir/a.");

	// Repeated separators are merged
	test_split("a//b.txt",      "a",          "b",       "txt", "a/b.txt");
	test_split("/a///b.txt",    "/a",         "b",       "txt", "/a/b.txt");
	// No stray empty element in dir (policy of path_t: repeated separators not accepted)
	DRAIN_TEST("FilePath('a//b.txt'): dir elements", expectEqual, (int)FilePath("a//b.txt").dir.size(), 1);
	DRAIN_TEST("FilePath('/a///b.txt'): dir elements", expectEqual, (int)FilePath("/a///b.txt").dir.size(), 2);
	test_split("/usr/local/lib///drain/", "/usr/local/lib/drain", "", "", "/usr/local/lib/drain/");

	// Empty
	{
		FilePath p("");
		DRAIN_TEST("Empty string: empty", expectTrue, p.empty());
		DRAIN_CHECK(expectEqual, p.str(), "");
	}

	// Constructing from several parts, appending, replacing
	{
		FilePath p("/usr/local", "lib", "libdrain.a");
		DRAIN_CHECK(expectEqual, p.str(), "/usr/local/lib/libdrain.a");
		DRAIN_CHECK(expectEqual, p.tail, "libdrain");
		DRAIN_CHECK(expectEqual, p.extension, "a");

		FilePath q("/usr/local");
		q << "lib/libdrain.a";
		DRAIN_TEST("Append a string", expectEqual, q.str(), "/usr/local/lib/libdrain.a");
		DRAIN_TEST("Append: same as constructed", expectTrue, q == p);

		FilePath r("dir/a.txt");
		r.set("other/b.png");
		DRAIN_TEST("Set replaces the path", expectEqual, r.str(), "other/b.png");

		FilePath base("dir");
		base << FilePath("sub/b.png");
		DRAIN_TEST("Append a path", expectEqual, base.str(), "dir/sub/b.png");
	}

	// Comparing, copying, clearing, converting
	{
		FilePath a("a/b.txt");
		FilePath b(a);
		DRAIN_TEST("Copy equals the original", expectTrue, a == b);
		DRAIN_TEST("Different extension", expectFalse, a == FilePath("a/b.png"));
		DRAIN_TEST("Different directory", expectFalse, a == FilePath("c/b.txt"));
		DRAIN_TEST("Different name",      expectFalse, a == FilePath("a/c.txt"));

		const std::string s = a;
		DRAIN_TEST("Conversion to string", expectEqual, s, "a/b.txt");

		a.clear();
		DRAIN_TEST("Clear: empty", expectTrue, a.empty());
		DRAIN_TEST("Clear: copy unaffected", expectEqual, b.str(), "a/b.txt");
	}

	// Creating directories
	{
		namespace fs = std::filesystem;
		const fs::path root = fs::temp_directory_path() / ("drain-filepath-test-" + std::to_string(getpid()));
		const std::string nested = (root / "a" / "b").string();

		DRAIN_TEST("mkdir: nested directories", expectEqual, FilePath::mkdir(nested), 0);
		DRAIN_TEST("mkdir: created", expectTrue, fs::is_directory(root / "a" / "b"));
		DRAIN_TEST("mkdir: existing directory is fine", expectEqual, FilePath::mkdir(nested), 0);

		fs::remove_all(root);
		DRAIN_TEST("mkdir: cleaned up", expectFalse, fs::exists(root));
	}

}


int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	std::string pathStr  = "/usr/local/lib///drain/";
	// std::string pathStr2 = "//drain///libdrain.a";

	// typedef drain::FilePath::path_t path_t;

	if (argc < 2){
		std::cout << "Assigns paths (cumulatively, concatenating)\n";
		std::cout << "Usage: " << argv[0]  << " path  [path2 ...]\n";
		std::cout << "       " << argv[0]  << " test\n";
		std::cout << "Example: "<< argv[0] << " \"" << pathStr << "\" \n"; // << path.dir.separator << "'\n";
		return 0;
	}

	drain::FilePath path;
	std::cout << "empty: \t'"  << path << "'\n";
	path.debug();

	std::cout << "assigning str: \t'"  << pathStr << "'\n";
	path = pathStr;
	path.debug();
	path.clear();

	for (int i = 1; i < argc; ++i) {
		const char *arg = argv[i];
		if (path.empty()){
			std::cout << "assigning str: \t'"  << arg << "'\n";
			path = arg;
		}
		else {
			std::cout << "assigning path with str: \t'"  << arg << "'\n";
			path << arg;
		}
		path.debug();
	}
	// std::cout << "str: \t'"  << pathStr << "'\n";

	/*
	for (Path::const_iterator it = path.begin(); it != path.end(); ++it){
		std::cout << '\t' << *it  << '\n';
	}
	*/
	/*
	std::cout << "native:\t'" <<  path << "'\n";
	drain::FilePath path2("abc/123");
	path << path2;
	std::cout << "native:\t'" <<  path << "'\n";
	std::cout << "stl::copy() to stdout\n";
	std::copy(path.dir.begin(), path.dir.end(), std::ostream_iterator<path_t::value_type>(std::cout, ", "));
	std::cout << "\n";
	*/
	return 0;
}

