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


// valuereader deprecating

REQUIRE:  drain/{Caster,Castable,Log,RegExp,Sprinter,StringTools,TextStyleVT100,TypeUtils,Variable,VariableBase}.cpp
REQUIRE:  drain/util/{JSON,FilePath,FileInfo,Output,Input,TextReader}.cpp


g++ -I. drain/examples/JSONtree-example.cpp drain/util/{JSONwriter,JSON,JSONtree,TextReader,Caster,Castable,FilePath,Log,StringTools,RegExp,Variable}.cpp -o JSONtree-example

 */

#include <fstream>
#include <assert.h>

#include <drain/util/JSON.h>
#include <drain/util/Input.h>
#include <drain/util/Test.h>

/*
bool superDumper(const drain::JSONtree::node_data_t & data, std::ostream &ostr){
	ostr << "hey" << data << ' ';
	return true;
};
*/

// Deprecated
void dump_OLD(const std::string & sample, std::ostream & ostr= std::cerr){
	ostr << "->" << sample  << "<-" << '\n'; // TODO: detect trailing endline
	for (const char & c: sample){
		if ((c >= 'a') && (c <= 'z')){
			ostr << c;
		}
		else if ((c >= 'A') && (c <= 'Z')){
			ostr << c;
		}
		else {
			switch (c) {
			case ' ':
				ostr << '_';
				break;
			case '\t':
				ostr << "\\t";
				break;
			case '\r':
				ostr << "\\r";
				break;
			case '\n':
				ostr << "\\n";
				break;
			default:
				ostr << '\\' <<  static_cast<int>(c);
				break;
			}
		}
		ostr << ' ';

	}
}

/** Line by line check, and then dump.
 *
 *  TODO: add special treatment to drain::Test
 *
 */
// Deprecated
void compare_OLD(const std::string & sample, const std::string & reference){

	std::string::const_iterator sit = sample.begin();
	std::string::const_iterator rit = reference.begin();

	std::stringstream s;
	std::stringstream r;

	while (sit != sample.end()){

		if (rit == reference.end()){
			throw std::runtime_error("premature end (reference is shorter)");
		}

		// std::cerr << *sit;

		if ((*sit) != (*rit)){
			std::cerr << "error:\n";
			std::cerr << static_cast<int>(*sit) <<  "!=" << static_cast<int>(*rit) << "\n";
			std::cerr << "   sample: \n";
			dump_OLD(sample);
			std::cerr << '\n';
			std::cerr << "reference: \n";
			dump_OLD(reference);
			std::cerr << '\n';

			std::cerr << "   sample, last line: "; // << s.str() << '\n';
			dump_OLD(s.str());
			std::cerr << '\n';
			std::cerr << "reference, last line: "; // << r.str() << '\n';
			dump_OLD(r.str());
			std::cerr << '\n';

			throw std::runtime_error("test failed");
		}

		if (*sit == '\n'){
			//std::cerr << "sample:   " << s.str() << '\n';
			//std::cerr << "reference:" << r.str() << '\n';
			s.str("");
			r.str("");
		}
		s << *sit;
		r << *rit;
		// std::cerr << *sit;
		++sit;
		++rit;
	}

	if (rit != reference.end()){
		throw std::runtime_error("premature end (sample is shorter)");
	}

	// std::cerr << "OK\n";

}

// Deprecated
void test_OLD(const drain::JSONtree & json, const std::string & reference){
	std::stringstream sstr;
	drain::Sprinter::toStream(sstr, json, drain::Sprinter::jsonLayout);
	try {
		std::cout << sstr.str() << std::endl;
		compare_OLD(sstr.str(), reference);
	}
	catch (const std::exception & e){
		std::cerr << "\nTreeUtils::dump:\n";
		drain::TreeUtils::dump(json, std::cerr);
		std::cerr << "\nJSON Sprinter stream:\n";
		drain::Sprinter::toStream(std::cerr, json, drain::Sprinter::jsonLayout);
		throw e;
	}
}

// Deprecated
void test_OLD(const std::string & title, const drain::JSONtree & json, const std::string & reference){
	std::cerr << "" << title << '\n';
	test_OLD(json, reference);
	std::cerr << "[ OK ]\n\n";
}



void run_tests(){

	using namespace drain;

	// Initial test: check that comparison of char arrays and literal char arrays work.
	// compare_OLD("[1,2,3]", R"#([1,2,3])#");
	DRAIN_TEST("Empty structure", expectEqual, std::string("[1,2,3]"), R"#([1,2,3])#");
	std::cerr <<  '\n'; // TODO: remove


	// Hexadecimal numbers are accepted as values (REVISED 2026); Castable cannot convert them, JSON::readValue does.
	{
		drain::Variable v;
		drain::JSON::readValue("0x1F", v);
		DRAIN_TEST("Hexadecimal value", expectEqual, (int)v, 31);
		DRAIN_TEST("Hexadecimal value, type", expectTrue, v.getType() == typeid(int));
		drain::JSON::readValue("-0x10", v);
		DRAIN_TEST("Negative hexadecimal value", expectEqual, (int)v, -16);
		drain::Variable w;
		drain::JSON::readValue("0xFFFFFFFF", w);
		DRAIN_TEST("Large hexadecimal value, long int", expectTrue, w.getType() == typeid(long int));
		DRAIN_TEST("Large hexadecimal value", expectEqual, (long int)w, 4294967295L);
		drain::Variable d;
		drain::JSON::readValue("017", d);
		DRAIN_TEST("Leading zero is not octal", expectEqual, (int)d, 17);
	}

	// Elementary tests - outputting data only.
	DRAIN_TEST_SSTR("Empty structure", JSONtree(), "{}");
	DRAIN_TEST_SSTR("Empty structure", JSONtree(), "{}");

	DRAIN_TEST_SSTR("Empty structure", JSONtree(), "{}");
	DRAIN_TEST_SSTR("Boolean", JSONtree()=true,  "true");
	DRAIN_TEST_SSTR("Boolean", JSONtree()=false, "false");
	DRAIN_TEST_SSTR("Integer", JSONtree()=123, "123");
	DRAIN_TEST_SSTR("Float",   JSONtree()=123.456, "123.456");
	DRAIN_TEST_SSTR("Char",    JSONtree()='x', R"#("x")#");
	DRAIN_TEST_SSTR("String",  JSONtree()="Hello, world!", R"#("Hello, world!")#");

	// Ambiguity: subtree has no children (OK), but data is explicitly set to null
	// Currently, caster does not support null_ptr – it only support unset type (void) and zero size.
	DRAIN_TEST_SSTR("Null",    JSONtree()=nullptr,  "{}"); // could (should?) be: null

	JSONtree json;

	json["A"] = nullptr;
	json["B"] = true;
	json["C"] = 'c';
	json["D"] = "test";
	json["E"] = "";
	json["F"] = 1.2345E+02;
	json["G"] = static_cast<unsigned short>(0xffff);
	json["H"] = static_cast<signed short>(-1024);
	json["I"] = 123456789; // data
	json["J"] = {1.1, 2.22, 3.333};
	json["K"] = {4, 55, 666};

	//const char * s = R"JS("koe")JS";

	DRAIN_TEST_SSTR("Extensive", json,  R"#({
  "A": {},
  "B": true,
  "C": "c",
  "D": "test",
  "E": "",
  "F": 123.45,
  "G": 65535,
  "H": -1024,
  "I": 123456789,
  "J": [1.1,2.22,3.333],
  "K": [4,55,666]
})#");

	/** JSONtree is a partial implementation of JSON, defined in..
	 *
	 *  In addition, as JSONtree is a specialization of UnorderedMultiTree ,
	 *  each node contains two essential members:
	 *  - the set of children, accessible via getChildren() or automatic iterators recursively creating subtree structures.
	 *  - the data, accessible directly \c data member or with redefined arrow operator, supporting basic storage stypes and vectors of basic storage types.
	 *  The JSONtree is UnorderedMultiTree of type EXLUSIVE, meaning that a node can have either children (subtree) or data but not both.
	 *
	 *  For example, assigning a string means adjusting \c data member AND deleting the possible children - exclusion indeed.
	 *  On the other hand, if the data is assigned not its hosting tree node, but through \c data member itself, the children will not be deleted
	 *  – the node does not know about the assignment. Examples below.
	 *
	 *
	 *
	 *
	 */
	json.clear();
	DRAIN_TEST_SSTR("Cleared", json, R"#({})#");

	json["A"] = 'a';
	json("B/2")    = 2;
	json(JSONtree::path_t("C", "3")) = 3.3;
	json.addChild("D") = "d";
	DRAIN_TEST_SSTR("Reconstructed", json, R"#({
  "A": "a",
  "B": {
    "2": 2
  },
  "C": {
    "3": 3.3
  },
  "D": "d"
})#");

	// Oddities
	json.data = "blocker";
	DRAIN_TEST_SSTR("Blocked", json, R"#("blocker")#");

	json.clear();

	// EXCLUSIVE mode: value removed upon child (subtree) assigment.
	DRAIN_TEST("", expectTrue, json["A"].data.empty());
	DRAIN_TEST("", expectTrue, json["A"].data.getType() == typeid(void));

	// EXCLUSIVE mode: children removed upon value assigment.
	json["A"] = {1,2,3};
	// drain::TreeUtils::dump(json, std::cerr);
	// std::cerr.put('\n');
	DRAIN_TEST("", expectFalse, json["A"].hasChildren());
	DRAIN_TEST("", expectFalse, json["A"].empty());
	DRAIN_TEST("", expectFalse, json["A"].data.empty());
	DRAIN_TEST("", expectTrue, json["A"].data.getElementCount() == 3);
	DRAIN_TEST("", expectTrue, json["A"].data.getType() == typeid(int));

	json["B"] = "Hello!";
	json["C"] = {true, false, true};

	//json.data = "JSON"; // title
	std::cerr << "\nJSON dump:\n";
	drain::TreeUtils::dump(json, std::cerr);
	std::cerr << "\nJSON Sprinter stream:\n";
	drain::Sprinter::toStream(std::cerr, json, drain::Sprinter::jsonLayout);
	std::cerr.put('\n');
	std::cerr << "- - -" << '\n';

	CheckJSON checkJSON;
	TreeUtils::traverse(checkJSON, json);

	/*
	std::cerr << "\nTreeUtils::dump: \n";
	drain::TreeUtils::dump(json, std::cerr);
	std::cerr << "\nJSON Sprinter stream:  'empty' blocks iterating the children:\n";
	drain::Sprinter::toStream(std::cerr, json, drain::Sprinter::jsonLayout);
	std::cerr << "\n";
	*/

	json.data.clear(); // yields empty string
	json.data.reset(); // clears also the type
	std::cerr << "\nJSON Sprinter stream:  children reappear...\n";
	drain::Sprinter::toStream(std::cerr, json, drain::Sprinter::jsonLayout);
	std::cerr << "\n";

	json = "reset"; // yields empty string
	std::cerr << "\nJSON Sprinter stream:  children finally deleted\n";
	drain::Sprinter::toStream(std::cerr, json, drain::Sprinter::jsonLayout);
	std::cerr << "\n";
	std::cerr << "\nTreeUtils::dump: should have 'reset' only\n";
	drain::TreeUtils::dump(json, std::cerr);

	return;

	/*
	json.data = "JSON"; // correct later (with assign)
	std::cerr << "\nJSON Sprinter stream:\n";
	drain::Sprinter::toStream(std::cerr, json, drain::Sprinter::jsonLayout);
	drain::TreeUtils::dump(json, std::cerr);
	std::cerr.put('\n');

	json["A"]["a1"] = "first";
	json["A"]["a2"] = {1,22,333};
	json["A"].addChild("a3");
	drain::TreeUtils::dump(json, std::cerr); // , superDumper
	std::cerr.put('\n');
	std::cerr << "\nJSON Sprinter stream:\n";
	drain::Sprinter::toStream(std::cerr, json, drain::Sprinter::jsonLayout);
	std::cerr.put('\n');

	std::cerr << "A debug: "; //<< '\n';
	json["A"].data.info(std::cerr);
	std::cerr.put('\n');

	std::cerr << "Dummy debug: "; //<< '\n';
	json.getEmpty().data.info(std::cerr);
	std::cerr.put('\n');
	*/

}


int main(int argc, char **argv){

	drain::Logger mout(__FILE__, __FUNCTION__);
	drain::getLog().setVerbosity(LOG_INFO);

	if (argc == 1){

		std::cerr << "Usage:\n\t"   << argv[0] << " (<json-file> | <path>:<attr>=<value> <path2>:<attr>=<value2> ... )\n";
		std::cerr << "Example:\n\t" << argv[0] << " test\n";
		std::cerr << "Example:\n\t" << argv[0] << " test.json\n";
		std::cerr << "Example:\n\t" << argv[0] << " /metadata:comment=Hello /product/parameters:altitude=2500\n";

		return 1;
	}
	else if (argc == 2){
		if (strcmp(argv[1], "test") == 0){
			run_tests();
		}
		return 0;
	}

	drain::JSONtree json;

	for (int i = 1; i < argc; ++i) {

		std::string arg(argv[i]);

		/// Special: recognize assignment /path/abc/def:key=value
		size_t j = arg.find(':');
		if (j != std::string::npos){
			mout.unimplemented("code");
			/*
			drain::JSONtree::path_t path = arg.substr(0,j);
			if (json.hasPath(path))
				std::cout << "Note: has already " << path << '\n';
			std::string attr = arg.substr(j+1);
			size_t k = attr.find('=');
			if (k != std::string::npos){
				drain::Variable & v = json(path).data[attr.substr(0, k)];
				drain::JSON::readValue(attr.substr(k+1), v);
				// json(path).data[attr.substr(0, k)] = attr.substr(k+1);
			}
			else {
				json(path).data[attr] = "";
			};
			*/
		}
		else { // File
			drain::Input infile(argv[i]);
			drain::JSON::readTree(json, infile);
		}

	}

	/*
	typedef std::list<tree_t::path_t> pathlist_t;
	pathlist_t paths;
	t.getPaths(paths);
	std::cout << "Paths: " << '\n';
	for (typename pathlist_t::const_iterator it = paths.begin(); it != paths.end(); ++it){
		std::cout << '"' << *it << '"' << '\n';
	}*/


	std::cerr << "TREE structure: " << '\n';
	drain::TreeUtils::dump(json, std::cerr);
	std::cerr << '\n';

	std::cerr << "Paths list: " << '\n';
	std::list<drain::JSONtree::path_t> paths;
	drain::TreeUtils::getPaths(json, paths);
	drain::Sprinter::toStream(std::cerr, paths,"\n");
	std::cerr << '\n';

	std::cerr << "JSON code: " << '\n';
	drain::Sprinter::toStream(std::cerr, json, drain::Sprinter::jsonLayout);
	std::cerr << '\n';

	// std::map<std::string, unsigned short> m = {{"A",1}, {"b", 23}, {"c", 456}};
	// std::cout << drain::sprinter(m) << '\n';
	// std::cout << drain::sprinter(m,"|,|", "{,}", "<:>", "''") << '\n';
	// std::cout << drain::sprinter(m,"-=", "[]") << '\n';
	// std::map<std::string, drain::VariableMap> m;
	/*
	drain::UnorderedMultiTree<drain::Variable> m;
	m["first"] = "test string";
	m["second"].data << 1.0 << 2.0 << 3.0;
	*/
	//std::cout << drain::sprinter(m, drain::Sprinter::jsonLayout) << '\n';


	/*
	std::cerr << "INI: " << '\n';
	drain::JSONtree::writeINI(json, std::cout);
	std::cerr << '\n';
	*/

	//drain::sprinter(json).str();
	//std::cerr << drain::sprinter(json, drain::Sprinter::jsonLayout).str() << '\n';


	return 0;
}


