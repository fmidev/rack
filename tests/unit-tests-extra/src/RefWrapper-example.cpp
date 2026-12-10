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

  REQUIRE: drain/{Caster,Castable,FlexibleVariable,Log,Reference,RegExp,Sprinter,StringTools,TypeUtils,TextStyleVT100,Variable,VariableBase}.cpp

  g+ + -I. drain/examples/FlexMap-example.cpp drain/util/{Caster,Castable,JSONwriter,RegExp,StringTools,Variable}.cpp -o FlexMap-example

 */
#include <iostream>
#include <stdexcept>
#include <iterator>


#include <drain/Reference.h>
#include <drain/util/VariableMap.h>

using namespace drain;

template <class T>
class Ref_Wrapper {

public:

	//typedef T type;

	inline
	Ref_Wrapper() : ptr(NULL) {
	}

	inline
	Ref_Wrapper(T & ref) : ptr(&ref) {
	}

	inline
	Ref_Wrapper(const Ref_Wrapper & wrapper) : ptr(wrapper.ptr) {
	}

	inline
	Ref_Wrapper & operator=(const Ref_Wrapper& wrapper){
		ptr = wrapper.ptr;
		return *this;
	};

	inline
	Ref_Wrapper & operator=(const T & x){
		ptr = &x;
		return *this;
	};

	inline
	Ref_Wrapper & operator=(T & x){
		ptr = &x;
		return *this;
	};

	operator T & () const {
		return *ptr;
	}



private:

	T* ptr;

};

/**
 *   FlexVariable combines behaviour of Variable and Referencer: it is like a Variable that can be relinked to an external variable.
 */
int main(int argc, char **argv){

	if (argc < 2){
		std::cout << "FlexMap demo\n";
		std::cout << "Creates entries: int i, float f and std::string s. Assign these on the command line.\n";
		std::cout << "See also: SmartMap-example\n";
		std::cout << "Example: " << argv[0] << " 123,0.25,hello s=hello i=5.67,hello x=1,s=test\n";
		// return 1;
	}

	// UNUSED: long int   i = 123;
	double d = 456.789;
	std::string s = "Hello, world!";
	std::vector<double> dd(3, 12.34);

	/**
	  FlexVariable flex;
	  flex.link(dd).setOutputSeparator(':');
	  std::cout << flex << "\n";
	  std::cout << "\n";
	*/

	std::cout << "Init Referencer \n";
	Reference r(d);
	//r.toJSON(std::cout);
	std::cout << sprinter(r) << '\n';

	std::cout << "Init  Variable \n";
	Variable v(typeid(float));
	//v << 5 << 4 << 3 << 2 << 1;
	v << 1 << 2.34;
	v.fillArray = true;
	//v.toJSON(std::cout);
	std::cout << sprinter(v) << '\n';

	/*
	enum Test {EKA, TOKA};
	Test test;
	r.link(test);
	*/

	//typedef std::map<std::string, Ref_Wrapper<Castable> > smap;
	//typedef SmartMap<Ref_Wrapper<Castable> > smap;
	typedef FlexVariableMap smap;
	smap m;
	m["ref1"] = r;
	m["var1"] = v;


	Reference r2; //((const Referencer &)r);
	d = 3.14;
	m["ref2"] = r2; // no value yet

	Castable c(d);

	std::cout << "ref.link() \n";

	r2.link(c);
	//m["ref2"].link(r2); // copies current(!) ptr
	r2 = 56.789;
	std::cout << "Ref <-Cast: " << std::endl;
	// r2.toJSON(std::cout);
	std::cout << sprinter(r2) << '\n';

	//r2.link(r);
	r2 = 123456.789;
	std::cout << "Ref <-Ref: ";
	//r2.toJSON(std::cout);
	std::cout << sprinter(r2) << '\n';

	//r2.link(v);
	std::cout << "Ref2\n";
	// r2.toJSON(std::cout);
	std::cout << sprinter(r2) << '\n';

	r2 = 123456.789;
	std::cout << "Ref2 (scalar assigned)\n";
	// r2.toJSON(std::cout);
	std::cout << sprinter(r2) << '\n';

	v << 3 << 4 << 5 << 6;
	//r2.link(v); // IMPORTANT!
	std::cout << "Ref2  (scalars appended to Variable)\n";
	// r2.toJSON(std::cout);
	std::cout << sprinter(r2) << '\n';
	//std::cout << "Ref <-Var " << r2.getType().name() << '\n';


	std::cout << '\n';

	for (const auto & entry: m){
		std::cout << entry.first << ':';
		//((Castable &)entry.second).toJSON(std::cout);

		std::cout << sprinter(entry.second) << '\n';
		// std::cout << it->second << '\n';
	}

	//std::copy(m.begin(), m.end(), std::ostream_iterator<Castable &>(std::cout, "\n"));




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


