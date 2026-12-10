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

  REQUIRE: drain/{Caster,Castable,FlexibleVariable,Log,Reference,RegExp,Sprinter,StringTools,TextStyleVT100,TypeUtils,Variable,VariableBase}.cpp

 */
#include <iostream>
#include <stdexcept>
#include <iterator>
#include <drain/Reference.h>
#include <drain/util/VariableMap.h>
#include <drain/util/Test.h>
#include <cstring>

using namespace drain;

/**
 *   FlexVariable combines behaviour of Variable and Referencer: it is like a Variable that can be relinked to an external variable.
 */
void run_tests(){

	double d = 456.789;
	Reference r(d);
	Variable v(typeid(float));
	v << 1.2 << 3.45  << 6.789;
	DRAIN_TEST("Variable: array", expectEqual, v.getElementCount(), 3);

	FlexVariableMap m;
	m["r"] = r;
	m["v"] = v;
	Reference r2;
	m["r2"] = r2;
	DRAIN_TEST("FlexVariableMap: size", expectEqual, m.size(), 3);
	DRAIN_TEST("copied Reference: value", expectEqual, (double)m["r"], 456.789);
	DRAIN_TEST("copied Variable: array", expectEqual, m["v"].getElementCount(), 3);
	DRAIN_TEST("copied Variable: element", expectEqual, m["v"].get<float>(2), 6.789f);

	FlexVariableMap m2(m);
	DRAIN_TEST("copy constructor: size", expectEqual, m2.size(), 3);
	DRAIN_TEST("copy constructor: value", expectEqual, (double)m2["r"], 456.789);

	FlexVariableMap m3;
	m3 = m;
	DRAIN_TEST("assignment: size", expectEqual, m3.size(), 3);
	DRAIN_TEST("assignment: array", expectEqual, m3["v"].getElementCount(), 3);

	m2.clear();
	DRAIN_TEST("clear", expectEqual, m2.size(), 0);
	m2["new"] = 1234567;
	int n = m2["new"];
	DRAIN_TEST("new entry", expectEqual, n, 1234567);
	m2["r"].link(n);
	DRAIN_TEST("linked entry: value", expectEqual, (int)m2["r"], 1234567);
	m2["r"] = 42;
	DRAIN_TEST("linked entry: target modified", expectEqual, n, 42);

	m2.importCastableMap(m);
	DRAIN_TEST("importCastableMap: size", expectEqual, m2.size(), 4);
	DRAIN_TEST("importCastableMap: array", expectEqual, m2["v"].getElementCount(), 3);
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	if (argc < 2){
		std::cout << "FlexMap demo\n";
		std::cout << "Creates entries: int i, float f and std::string s. Assign these on the command line.\n";
		std::cout << "See also: SmartMap-example\n";
		std::cout << "Example: " << argv[0] << " 123,0.25,hello s=hello i=5.67,hello x=1,s=test\n";
		// return 1;
	}

	// UNUSED: long int   i = 123;
	double d = 456.789;
	// std::string s = "Hello, world!";
	// std::vector<double> dd(3, 12.345);

	std::cout << "Init Referencer \n";
	Reference r(d);
	//r.toJSON(std::cout);
	r.info();
	std::cout << '\n';

	std::cout << "Init  Variable \n";
	Variable v(typeid(float));
	//v << 5 << 4 << 3 << 2 << 1;
	v << 1.2 << 3.45  << 6.789;
	v.info();
	v.fillArray = true;
	//v.toJSON(std::cout);
	std::cout << '\n';

	std::cout << '\n';
	//typedef SmartMap<Ref_Wrapper<Castable> > smap;
	//typedef FlexVariableMap smap;
	FlexVariableMap m;
	m["r"] = r;
	m["v"] = v;
	// m["s"] = s;
	// m["dd"] = dd;

	Reference r2; //((const Referencer &)r);
	m["r2"] = r2; // no value yet

	m.dump();

	Castable c(d);
	d = 3.14;

	std::cout << "ref.link() \n";
	/*
	r2.relink(c);
	m["r2"].relink(r2); // copies current(!) ptr
	r2 = 56.789;
	std::cout << "Ref <-Cast: \n";
	//r2.toJSON(std::cout);
	m.dump();
	std::cout << '\n';

	r2.relink(r);
	r2 = 12345.67;
	std::cout << "r, r2 info: ";
	r.info();
	std::cout << '\n';
	r = 456.78;
	r2.info();
	std::cout << '\n';
	std::cout << "Ref <-Ref: \n";
	//r2.toJSON(std::cout);
	m.dump();
	std::cout << '\n';

	r2.relink(v);
	std::cout << "Ref2\n";
	//r2.toJSON(std::cout);
	m.dump();
	std::cout << '\n';

	r2 = 123456.789;
	std::cout << "Ref2 (scalar assigned)\n";
	m.dump();
	// r2.toJSON(std::cout);
	std::cout << '\n';

	v << 3 << 4 << 5 << 6;
	r2.relink(v); // IMPORTANT!
	std::cout << "Ref2  (scalars appended to Variable)\n";
	m.dump();
	// r2.toJSON(std::cout);
	std::cout << '\n';
	//std::cout << "Ref <-Var " << r2.getType().name() << '\n';
	*/

	std::cout << '\n';

	/*
	for (FlexVariableMap::const_iterator it = m.begin(); it != m.end(); ++it){
		std::cout << it->first << ':';
		((Castable &)it->second).toJSON(std::cout);
		std::cout << '\n';
		// std::cout << it->second << '\n';
	}
	*/

	//std::copy(m.begin(), m.end(), std::ostream_iterator<Castable &>(std::cout, "\n"));
	m.dump();
	std::cout << '\n';

	std::cout << "Copy constr.\n";
	FlexVariableMap m2(m);
	m2.dump();
	std::cout << '\n';

	//m2.clear();
	std::cout << "Assign\n";
	m2 = m;
	m2.dump();
	std::cout << '\n';

	std::cout << "New map\n";
	m2.clear();
	m2["new"] = 1234567;
	int n = m2["new"];
	m2["r"].link(n); // redefine
	m2.dump();
	std::cout << '\n';

	std::cout << "Import\n";
	m2.importCastableMap(m);
	m2.dump();
	std::cout << '\n';


	m2.clear();

	exit(0);

	/*
	FlexVariableMap flexMap;
	flexMap.arraySeparator = ':';

	flexMap["int"].link(i);
	flexMap["dbl"].link(d);
	flexMap["str"].link(s);
	flexMap["vct"].link(v).setSeparator(':');
	std::cout << flexMap["vct"] << "\n";
	std::cout << flexMap << "\n";
	std::cout << "\n";

	//flexMap.getKeys(std::cout);	std::cout << "\n\n";

	FlexVariableMap::iterator it = flexMap.begin();

	for (int j=1; j<argc; ++j){

		if (it == flexMap.end()){
			it = flexMap.begin();
			if (it == flexMap.end()){
				std::cerr << "Error: empty map" << std::endl;
				exit(1);
			}
		}

		const char *s = argv[j];
		//std::cout << "Arg " << j << ":\t" << s << '\n';

		// Check if s is presenting a number
		float f = atof(s);
		int i   = atoi(s);
		if (f > 0.0){

			std::cout << "flexMap[\"" << it->first << "\"] = ";
			if (f > (float)i){
				std::cout << "(float)" << f;
				it->second = f;
			}
			else {
				std::cout << "(int)" << i;
				it->second = i;
			}
			std::cout << '\n';
			++it;
		}
		else {
			std::cout << "Assigning to whole map: flexMap.setValues(\"" << s << "\")\n";
			flexMap.setValues(s);
		}

		// flexMap.getKeys(std::cout);
		// std::cout << "\n\n";
		std::cout << " => " << flexMap << "\n";
		std::cout << "\n\n";


	}
	 */

	return 0;
}


