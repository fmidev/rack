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

  REQUIRE: drain/{Caster,Castable,FlexibleVariable,Log,RegExp,Sprinter,StringTools,TextStyleVT100,TypeUtils,Variable,VariableBase}.cpp
 */
#include <iostream>
#include <stdexcept>
#include <drain/FlexibleVariable.h>
#include <drain/util/ReferenceMap.h>
#include <drain/util/VariableMap.h>
#include <drain/util/Test.h>
#include <cstring>

using namespace drain;

void info(const drain::Castable & c){
	c.info(std::cout);
	/*
	std::cout << "  ";
	.valueToJSON(std::cout);
	std::cout << "  " << Type::call<simpleName>(c.getType()) << '(' << (c.getElementSize()*8) << ')';
	size_t n = c.getElementCount();
	if (n > 1){
		std::cout << " * " << n;
	}
	*/
	//std::cout << '\n';
}

/**
 *   FlexVariable combines behaviour of Variable and Referencer: it is like a Variable that can be relinked to an external variable.
 */
/// Returns true if the function throws an exception.
template <class F>
bool throws(F func){
	try {
		func();
	}
	catch (const std::exception &e) {
		return true;
	}
	return false;
}

/// Checks of the two modes of FlexibleVariable: own memory (Variable mode) and linked external memory (Reference mode).
void run_tests(){

	FlexibleVariable flex;

	// PART 1: Variable mode
	DRAIN_TEST("initially not linking", expectFalse, flex.isLinking());
	flex = 12.5f;
	DRAIN_TEST("float: type", expectTrue, flex.getType() == typeid(float));
	DRAIN_TEST("float: value", expectEqual, (float)flex, 12.5f);
	flex = 7;
	DRAIN_TEST("int assigned to float: value", expectEqual, (float)flex, 7.0f);
	flex = "hello";
	DRAIN_TEST("non-numeric string assigned to float: 0 (type stays)", expectEqual, (float)flex, 0.0f);
	flex.reset();
	flex = "hello";
	DRAIN_TEST("string assigned after reset: type", expectTrue, flex.isString());
	DRAIN_TEST("string assigned after reset: value", expectEqual, flex.toStr(), "hello");

	flex.reset();
	flex.setType(typeid(double));
	std::vector<double> dstVect(5, 12.34);
	flex = dstVect;
	DRAIN_TEST("vector assigned: count", expectEqual, flex.getElementCount(), 5);
	DRAIN_TEST("vector assigned: element", expectEqual, flex.get<double>(4), 12.34);

	// PART 2: Reference mode
	float dstF = 456.789;
	flex.link(dstF);
	DRAIN_TEST("linked: isLinking", expectTrue, flex.isLinking());
	DRAIN_TEST("linked: value", expectEqual, (float)flex, 456.789f);
	flex = 2.5f;
	DRAIN_TEST("linked: assignment goes to target", expectEqual, dstF, 2.5f);
	flex = 3;
	DRAIN_TEST("linked: int converted to target", expectEqual, dstF, 3.0f);
	flex = "1.25";
	DRAIN_TEST("linked: string converted to target", expectEqual, dstF, 1.25f);

	// NOTE: linking a std::vector directly does not compile; use a pointer, type and count
	std::vector<float> dstVec2(3, 1.0f);
	flex.link(dstVec2.data(), typeid(float), dstVec2.size());
	DRAIN_TEST("linked vector: count", expectEqual, flex.getElementCount(), 3);
	flex = 5.0f;
	DRAIN_TEST("linked vector: scalar assigned to first element only", expectEqual, (dstVec2[0] == 5.0f) && (dstVec2[1] == 1.0f), true);
	flex.fillArray = true;
	flex = 6.0f;
	DRAIN_TEST("linked vector: fillArray sets all", expectEqual, (dstVec2[0] == 6.0f) && (dstVec2[2] == 6.0f), true);
	flex.fillArray = false;

	// By design: setType() is the forcing variant. On a linked FlexibleVariable it throws nothing but logs a warning: the variable
	// gets detached from the target and turns to an internal (Variable mode) one; the target is left intact.
	// To keep the link, requestType() is used (see below).
	{
		float target = 456.789;
		FlexibleVariable f2;
		f2.link(target);
		f2.setType(typeid(int));
		DRAIN_TEST("linked + setType: detached, type changed", expectTrue, f2.getType() == typeid(int));
		DRAIN_TEST("linked + setType: target untouched", expectEqual, target, 456.789f);
		f2 = 5;
		DRAIN_TEST("linked + setType: assignment no more goes to target", expectEqual, target, 456.789f);
	}
	{
		float target = 456.789;
		FlexibleVariable f3;
		f3.link(target);
		f3.requestType(typeid(int));
		DRAIN_TEST("linked + requestType: stays linked", expectTrue, f3.isLinking());
		DRAIN_TEST("linked + requestType: type of the target", expectTrue, f3.getType() == typeid(float));
		f3 = 5;
		DRAIN_TEST("linked + requestType: assignment goes to target", expectEqual, target, 5.0f);
	}

	// Original variable untouched by relinking
	Variable v;
	v = 0.12f;
	flex.link(dstF);
	flex = 9.0f;
	DRAIN_TEST("unrelated variable unchanged", expectEqual, (float)v, 0.12f);
	DRAIN_TEST("relinked: assignment goes to the new target", expectEqual, dstF, 9.0f);

	flex.reset();
	DRAIN_TEST("reset: not linking", expectFalse, flex.isLinking());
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
		return 1;
	}

	int   dstI = 123;
	float dstF = 456.789;
	std::vector<double> dstVect(5, 12.34);


	FlexibleVariable flex;

	//std::cout <<
	for (int j=1; j<argc; ++j){

		const char *s = argv[j];

		std::cout << "Arg " << j << ":\t" << s << '\n';
		std::cout << '\n';

		std::string str(s);

		std::cout << "PART 1: Examples on using internal memory, 'Variable mode'; isLinking()==false.\n";
		flex.reset();

		float f = atof(s);
		std::cout << "Assign arg as a scalar float("<< f << "), type will be set accordingly: \n";
		flex = f;
		//flex.valueToJSON();
		info(flex);
		std::cout << "\n\n";

		int i = atoi(s);
		std::cout << "Assign arg as int("<< i << "): \n";
		flex = i;
		//flex.toJSON();
		info(flex);
		std::cout << "\n\n";

		std::cout << "Assign arg as char array \""<< s << "\": \n";
		flex = s;
		info(flex); //flex.toJSON();
		std::cout << "\n\n";

		std::cout << "Append arg as char array \""<< s << "\" (note: input conversion to sequence not yet implemented): \n";
		flex << s;
		info(flex); //flex.toJSON();
		std::cout << "\n\n";

		std::cout << "Set type to <double> and assign vector<double>(" << dstVect.size() << "): \n";
		flex.setType(typeid(double));
		flex = dstVect;
		info(flex); //flex.toJSON();
		std::cout << "\n\n";




		std::cout << "PART 2: Examples on using external variable, 'Reference mode'.\n"; //  (isLinking()==" << flex.isLinking() << ")\n"

		std::cout << "Link to float: "<< dstF <<" \n";
		flex.link(dstF);
		std::cout << "Try to change its type to <int>: \n";
		try {
			flex.setType(typeid(int));
		}
		catch (const std::exception &e) {
			std::cerr << e.what() << std::endl;
		}
		std::cout << "Assign arg as float ("<< f << "): \n";
		flex = f;
		info(flex); //flex.toJSON();
		std::cout << "\n\n";

		std::cout << "Assign arg as int ("<< i << "): \n";
		flex = i;
		info(flex); //flex.toJSON();
		std::cout << "\n\n";

		/*
		std::cout << "Relink to vector (above): \n";
		flex.link(dstVect);
		info(flex); //flex.toJSON();
		std::cout << "\n\n";
		*/

		std::cout << "Assign arg as float ("<< f << "), effects 1st elem only: \n";
		flex = f;
		info(flex); //flex.toJSON();
		std::cout << '\n';
		std::cout << "Set fill on, and re-assign 2x("<< f << "),  effects all elems: \n";
		flex.fillArray = true;
		flex = 2.0*f;
		info(flex); //flex.toJSON();
		//std::cout << "first element of the vector " << v[0] << '\n';
		std::cout << "\n\n";

		std::cout << "Assign string '"<< s << "' (assuming inputSeparator is defined)\n";
		flex.fillArray = false;
		flex = s;
		info(flex); //flex.toJSON();
		std::cout << "\n\n";

		std::cout << "Append arg as char array ("<< s << "); appending fails, input assigned to last elem: \n";
		flex << s;
		info(flex); //flex.toJSON();
		std::cout << "\n\n";

		std::cout << "Try to change base type: \n";
		try {
			flex.setType(typeid(unsigned long int));
		}
		catch (const std::exception &e) {
			std::cerr << e.what() << std::endl;
		}
		std::cout << "\n\n";

		std::cout << "Create Variable v (float): \n";
		Variable v; //(typeid(float));
		v = 0.12f;
		info(v); //v.toJSON();
		std::cout << "\n\n";

		std::cout << "Relink 'flex' to 'v' and assign f=" << f<< ": \n";
		//flex.link(v);
		//flex.link((Castable &)v);
		flex = f;
		info(flex); //flex.toJSON();
		//info(v); //flex.toJSON();
		std::cout << "\n\n";

		std::cout << "Assign arg '" << s << "': \n";
		flex = s;
		info(flex); //flex.toJSON();
		std::cout << "\n\n";

		std::cout << "Original Variable: \n";
		info(v); //v.toJSON();
		std::cout << "\n\n";

		std::cout << "Try to change type: \n";
		try {
			flex.setType(typeid(unsigned long int));
		}
		catch (const std::exception &e) {
			std::cerr << e.what() << std::endl;
		}

		std::cout << "Try to change size: \n";
		try {
			flex.setSize(4);
		}
		catch (const std::exception &e) {
			std::cerr << e.what() << std::endl;
		}

		std::cout << "Target Variable (set): \n";
		info(v); //v.toJSON();
		std::cout << "\n\n";


	}

	return 0;
}

