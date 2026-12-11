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

#include <cassert>
#include <iostream>
#include <sstream>

#include <drain/Log.h>
#include <drain/Type.h>
#include <drain/UniTuple.h>

#include <drain/Castable.h>
#include <drain/Reference.h>
#include <drain/Variable.h>
#include <drain/FlexibleVariable.h>

#include <drain/util/Range.h>
#include <drain/util/Test.h>
#include <cstring>


using namespace drain;


/// Checks if the value assigned to a drain::Castable stays same when reassigned.
struct CastableTester {

	/**
	 *  \tparam T - base type
	 *  \param  t - destination Type object
	 */
	template <class T>
	static inline
	void callback(drain::Castable & c){
		//std::cout << "CastableTester::" << __FUNCTION__ << ':';
		const T x = c;
		c = x;

		std::cout << "Native: " << TypeName<T>::str() << '(' << x << ')' << " -> Castable ";
		c.info(std::cout);
		//std::cout << " <- " << TypeName<T>::str() << '\n';
		std::cout << '\n';


		const T y = c;
		if (x != y){
			drain::Logger mout(__FILE__, __FUNCTION__);
			mout.warn("Re-assign test failed: '", x, "' != '", y, "'");
		}
		//assert(("Re-assign test failed", x == y));
		std::cout << '\n';
	}

};


template <>
void CastableTester::callback<void>(drain::Castable & c){
}

void testCastable(drain::Castable & c){
	drain::Type::call<CastableTester>(c, c.getType());
}

template <class S, class T>
void demo(const T & value, char outputSeparator = ','){

	std::cout << "Convert: " << TypeName<T>::str() << " -> " << TypeName<S>::str() << '\n';

	S data;
	drain::Castable c(data);
	c.setSeparator(outputSeparator);
	std::cout << "Castable:   ";
	testCastable(c = value);

	std::cout << "Reference: ";
	drain::Reference r;
	r.setSeparator(outputSeparator);
	r.link(data);
	testCastable(r = value);

	std::cout << "Variable:   ";
	drain::Variable v;
	v.setSeparator(outputSeparator);
	v.setType(typeid(S));
	testCastable(v = value);

	drain::FlexibleVariable fv;
	std::cout << "FlexVar, copied:   ";
	testCastable(fv = data);

	std::cout << "FlexVar, linked:   ";
	fv.link(data);
	testCastable(fv);

	std::cout << "Var=Cas:   ";
	v.reset();
	testCastable(v = c);


}

/// Tuple of N elements of type T
/**
 *  Uniformity means that all the elements are of same type unlike in std::tuple.
 *
 */


/// Checks of assigning values to and from Castables linked to native variables, References, Variables and FlexibleVariables.
void run_tests(){

	{
		int data = 0;
		Castable c(data);
		c = 12;
		DRAIN_TEST("int target <- int", expectEqual, data, 12);
		c = 3.9;
		DRAIN_TEST("int target <- double (truncated)", expectEqual, data, 3);
		c = "45";
		DRAIN_TEST("int target <- string", expectEqual, data, 45);
		c = std::string("67");
		DRAIN_TEST("int target <- std::string", expectEqual, data, 67);
		c = true;
		DRAIN_TEST("int target <- bool", expectEqual, data, 1);
		DRAIN_TEST("int target -> double", expectEqual, (double)c, 67.0 - 66.0);
		DRAIN_TEST("int target -> string", expectEqual, c.toStr(), "1");
		DRAIN_TEST("type is int", expectTrue, c.getType() == typeid(int));
		DRAIN_TEST("element count", expectEqual, c.getElementCount(), 1);
	}

	{
		double data = 0.0;
		Castable c(data);
		c = "123.45";
		DRAIN_TEST("double target <- string", expectEqual, data, 123.45);
		c = 7;
		DRAIN_TEST("double target <- int", expectEqual, data, 7.0);
		DRAIN_TEST("double target -> int", expectEqual, (int)c, 7);
		DRAIN_TEST("double target -> string", expectEqual, c.toStr(), "7");
	}

	{
		std::string data;
		Castable c(data);
		c = 12;
		DRAIN_TEST("std::string target <- int", expectEqual, data, "12");
		c = 1.5;
		DRAIN_TEST("std::string target <- double", expectEqual, data, "1.5");
		c = "Åland";
		DRAIN_TEST("std::string target <- char array", expectEqual, data, "Åland");
		DRAIN_TEST("std::string target -> string", expectEqual, c.toStr(), "Åland");
	}

	// The same value through all the variable classes, with all combinations of storage types
	{
		int data = 0;
		Reference r;
		r.link(data);
		r = 45.6;
		DRAIN_TEST("Reference<int> <- double", expectEqual, data, 45);

		Variable v;
		v.setType(typeid(int));
		v = 45.6;
		DRAIN_TEST("Variable<int> <- double", expectEqual, (int)v, 45);

		FlexibleVariable fv;
		fv = data;
		DRAIN_TEST("FlexibleVariable copy: value", expectEqual, (int)fv, 45);
		DRAIN_TEST("FlexibleVariable copy: not linking", expectFalse, fv.isLinking());
		fv.link(data);
		DRAIN_TEST("FlexibleVariable link: linking", expectTrue, fv.isLinking());
		fv = 9;
		DRAIN_TEST("FlexibleVariable link: target set", expectEqual, data, 9);

		v.reset();
		Castable c(data);
		v = c;
		DRAIN_TEST("Variable <- Castable: value", expectEqual, (int)v, 9);
		DRAIN_TEST("Variable <- Castable: type", expectTrue, v.getType() == typeid(int));
		data = 10;
		DRAIN_TEST("Variable <- Castable: independent copy", expectEqual, (int)v, 9);
	}

	// Output separator of arrays
	{
		// NOTE: a Castable cannot be linked to std::vector ("setPtr: unsupported type"), only to tuples (and scalars)
		drain::UniTuple<int,3> data = {1, 2, 3};
		Castable c(data);
		DRAIN_TEST("tuple: elements", expectEqual, c.getElementCount(), 3);
		DRAIN_TEST("tuple: default separator", expectEqual, c.toStr(), "1,2,3");
		c.setSeparator(':');
		std::stringstream sstr;
		sstr << c;
		DRAIN_TEST("tuple: custom separator in stream output", expectEqual, sstr.str(), "1:2:3");
		// QUIRK (known, left as is): toStr() and the conversion to std::string ignore the output separator (always ',').
		// Honouring it would change the output of all the arrays linked through a ReferenceMap (arraySeparator ':').
		DRAIN_TEST("tuple: custom separator, toStr() unchanged", expectEqual, c.toStr(), "1,2,3");
		DRAIN_TEST("tuple: custom separator, string conversion unchanged", expectEqual, std::string(c), "1,2,3");
		// toStr(char): explicit separator; the null char means the object's own output separator
		DRAIN_TEST("tuple: toStr(char) explicit", expectEqual, c.toStr(';'), "1;2;3");
		DRAIN_TEST("tuple: toStr(null) uses the output separator", expectEqual, c.toStr('\0'), "1:2:3");
		DRAIN_TEST("tuple: toStr(',') equals toStr()", expectEqual, c.toStr(','), c.toStr());
		c.setSeparator(0);
		sstr.str("");
		sstr << c;
		DRAIN_TEST("tuple: no separator in stream output", expectEqual, sstr.str(), "123");
		DRAIN_TEST("tuple: no separator, toStr() unchanged", expectEqual, c.toStr(), "1,2,3");
		DRAIN_TEST("tuple: no separator, toStr(null)", expectEqual, c.toStr('\0'), "123");
	}

	// Range tuple
	{
		Range<int> range(12, 34);
		Castable cr(range.tuple());
		DRAIN_TEST("tuple: output", expectEqual, cr.toStr(), "12,34");
		DRAIN_TEST("tuple: elements", expectEqual, cr.getElementCount(), 2);
		cr = 123;
		// By design: a scalar assigned to a tuple fills all the elements (Rack commands rely on it)
		DRAIN_TEST("tuple: scalar assigned to all elements", expectEqual, cr.toStr(), "123,123");
		cr << 5 << 6;
		DRAIN_TEST("tuple: append (shown, no change in size)", expectEqual, cr.getElementCount(), 2);
		// Appending to a fixed-size array does not grow it (and raises no error, left as is): each input is assigned to the last element, so only 6 remains
		DRAIN_TEST("tuple: append, resulting values", expectEqual, cr.toStr(), "123,6");
	}

	// Re-assigning the value does not change it (CastableTester)
	{
		double data = 12.5;
		Castable c(data);
		const double x = c;
		c = x;
		DRAIN_TEST("re-assign: unchanged", expectEqual, (double)c, 12.5);
	}
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	if (argc <= 1){
		std::cout << "Demonstration of assigning values to and from Castables, Variables and Referencers.\n";
		std::cout << "Usage:\n   " << argv[0] << " <input1> <input2> ... ]\n";
		std::cout << "Example:\n " << argv[0] << " 123.45  456.789E+6 Åland ... ]\n\n";
	}

	Range<double> reijo;

	for (int i=1; i<argc; ++i){

		const char *s = argv[i];
		std::cout << "Arg " << i << ":\t" << s << '\n';

		std::string str = s;
		int k = atoi(s);
		double d = atof(s);

		//std::cout << "Storage type: string\n";
		std::cout << "---------\n";
		demo<std::string>(s);
		demo<std::string>(k);
		demo<std::string>(d);

		std::cout << "---------\n";
		demo<char>(s,0);
		demo<char>(k,0);
		demo<char>(d,0);

		//std::cout << "Storage type: int\n";
		std::cout << "---------\n";
		demo<int>(s);
		demo<int>(k);
		demo<int>(d);

		//std::cout << "Storage type: double\n";
		std::cout << "---------\n";
		demo<double>(s);
		demo<double>(k);
		demo<double>(d);

	}

	std::cout << "---------\n\n";

	/*
	std::cout << "Storage type: vector<double>\n";
	std::vector<double> v(3); v[0]=1; v[1]=2; v[2]=3;
	Castable c(v);
	c.info(std::cout); //, '\n');
	c = std::vector<unsigned int>(2, 1234);
	c.info(std::cout); //, '\n');

	Referencer r;
	r.link(v);
	r = std::vector<double>(4, 678);
	r.info(std::cout); //, '\n');

	c = "test,0.2,712.122,192";
	c.info(std::cout); //, '\n');

	r.link(c);
	*/

	std::cout << "Storage type: unituple<2,int>\n";
	//std::pair<int,int> range(12,34);
	//std::pair<int,int> range(12,34);
	Range<int> range(12,34);
	Castable cr(range.tuple());
	//Castable cr(range);
	std::cout << cr << '\n';
	cr.info();
	std::cout << '\n';
	cr = 123;
	cr << 5 << 6;
	cr.info();
	std::cout << cr << '\n';


	return 0;
}
