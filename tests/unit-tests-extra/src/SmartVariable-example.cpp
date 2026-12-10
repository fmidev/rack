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

  REQUIRE: drain/{Castable,Caster,FlexibleVariable,Log,Reference,RegExp,Sprinter,StringTools,TextStyleVT100,TypeUtils,Variable,VariableBase}.cpp

 */
#include <iostream>
#include <stdexcept>

#include <unordered_map>

#include <drain/Variable.h>
#include <drain/FlexibleVariable.h>
#include <drain/Reference.h>
#include <drain/Type.h>

#include <drain/util/ReferenceMap.h>


// Applicable to all variable classes: Variable, Referencer, and FlexibleVariable.
template <class V, class T>
void testAssignment(V & v, const T & value){

	//drain::ReferenceMap reijo;

	//const std::string & varType = drain::TypeName<T>::str();
	const std::string & valueType = drain::TypeName<T>::str();
	const std::string & valueStr = drain::sprinter(value, drain::Sprinter::cppLayout).str();

	//std::cout << name << " = " << valueStr << "\n";
	//std::cout << "----------------------------\n";
	//std::cout << "" << name << " v; // ... \n";
	std::cout << "v = " << valueStr << "; // " << valueType << "\n";
	v = value;
	std::cout << " -> ";
	v.info(std::cout);
	std::cout << '\n';
	std::cout << '\n';
}


template <class V, class T>
inline
void testAssignmentList(V & v, std::initializer_list<T> values){
	 const std::initializer_list<T> & l = values;
	 testAssignment(v, l);
}


template <class V>
void testAssignments(V & variable){

	const std::string & n = drain::TypeName<V>::str();
	//variable.info(std::cout);
	std::cout << "ASSIGN " << n << " [" << variable.getType().name() << "]\n";
	std::cout << "----------------------------\n";

	bool b1 = true;
	bool b2 = false;
	int i = 123;
	float f = 12.345;
	double d = 1234.56789;
	const char *c = "45.67  C++ char array";
	std::string s("89.12  STL string");
	drain::UniTuple<float,4> tuple({0.5, 1.2, 3.3, 4.4});
	std::vector<double> v = {3.2, 4.5, 6.7, 8.9};
	std::initializer_list<int> i_inits = {1,2,3};


	testAssignment(variable, b1);
	testAssignment(variable, b2);
	testAssignment(variable, i);
	testAssignment(variable, f);
	testAssignment(variable, d);
	testAssignment(variable, c); // no var
	testAssignment(variable, s);
	testAssignment(variable, v); // no var
	testAssignment(variable, tuple);

	testAssignmentList(variable, {0, 1, 4, 9, 16});
	testAssignmentList(variable, {1.0,2.2,33.3});

	testAssignment(variable, drain::Variable(b1));
	testAssignment(variable, drain::Variable(b2));
	testAssignment(variable, drain::Variable(i));
	testAssignment(variable, drain::Variable(f));
	testAssignment(variable, drain::Variable(d));
	testAssignment(variable, drain::Variable(c));
	testAssignment(variable, drain::Variable(s));
	testAssignment(variable, drain::Variable(v));
	testAssignment(variable, drain::Variable(i_inits));

	testAssignment(variable, drain::FlexibleVariable(b1));
	testAssignment(variable, drain::FlexibleVariable(b2));
	testAssignment(variable, drain::FlexibleVariable(i));
	testAssignment(variable, drain::FlexibleVariable(f));
	testAssignment(variable, drain::FlexibleVariable(d));
	testAssignment(variable, drain::FlexibleVariable(c));
	testAssignment(variable, drain::FlexibleVariable(s));
	testAssignment(variable, drain::FlexibleVariable(v));
	testAssignment(variable, drain::FlexibleVariable(i_inits));

	drain::FlexibleVariable flex;
	testAssignment(variable, flex.link(b1));
	testAssignment(variable, flex.link(b2));
	testAssignment(variable, flex.link(i));
	testAssignment(variable, flex.link(f));
	testAssignment(variable, flex.link(d));
	//testAssignment(variable, flex.link(c));
	testAssignment(variable, flex.link(s));
	//testAssignment(variable, flex.link(v));
	//testAssignment(variable, flex.link(i_inits));
	testAssignment(variable, flex); // pure

	drain::Reference ref;
	testAssignment(variable, ref.link(b1));
	testAssignment(variable, ref.link(b2));
	testAssignment(variable, ref.link(i));
	testAssignment(variable, ref.link(f));
	testAssignment(variable, ref.link(d));
	//testAssignment(variable, ref.link(c));
	testAssignment(variable, ref.link(s));
	testAssignment(variable, ref); // pure drain::Referencer


	//std::cout << '\n';
}

/**
 *  T target - the object to which values are assigned
 */
template <class T>
void testAssignmentsSuper(const T & initValue){

	drain::Variable v = initValue;
	testAssignments(v);
	std::cout << '\n';

	T x = initValue;
	drain::Reference r(x);
	//r.link(x = initValue);
	testAssignments(r);
	std::cout << '\n';

	drain::FlexibleVariable f(initValue);
	testAssignments(f);
	std::cout << '\n';
	// Retry linked:
	f.link(x = initValue);
	testAssignments(f);
	std::cout << '\n';


}


/// Applicable to Variable and FlexibleVariable
template <class V, class T>
void testVariableInit(const T & value){

	//std::cout << "TEST\n";

	const std::string & n = drain::TypeName<T>::str();
	const std::string & t = drain::TypeName<T>::str();
	const std::string & v = drain::sprinter(value, drain::Sprinter::cppLayout).str();

	std::cout << n << ":  " << v << " [" << t << "]\n";
	std::cout << "----------------------------\n";

	std::cout << n <<" v(" << v << "); // init \n ";
	V v1(value);
	v1.info(std::cout);
	std::cout << '\n';

	std::cout  << n <<" v = " << v << "; // init + assign \n ";
	V v2 = value;
	v2.info(std::cout);
	std::cout << '\n';

	std::cout  << n <<" v;  v = " << v << "; // assign \n ";
	V v3;
	v3 = value;
	v3.info(std::cout);
	std::cout << '\n';

	std::cout << '\n';

}

template <class V, class T>
inline
void testVariableInitList(std::initializer_list<T> values){
	const std::initializer_list<T> & l = values;
	testVariableInit<V>(l);
}


template <class V>
void testInits(){

	testVariableInit<V>(false);
	testVariableInit<V>(123);
	testVariableInit<V>(12.456);
	// testVariableInit<V>("C++ char array");
	testVariableInit<V>(std::string("STL string"));
	testVariableInit<V>(std::vector<double>(3, 1.23));
	testVariableInit<V>(drain::UniTuple<float,4>({0.1, 2.2, 33.3, 444.4}));

	testVariableInitList<V>({0, 1, 4, 9, 16});
	testVariableInitList<V>({1.0,2.2,33.3});

	std::cout << '\n';
}


/**
 *   FlexVariable combines behaviour of Variable and Referencer: it is like a Variable that can be relinked to an external variable.
 */
int main(int argc, char **argv){


	if (argc < 0){
		std::cout << "FlexMap demo\n";
		std::cout << "Creates entries: int i, float f and std::string s. Assign these on the command line.\n";
		std::cout << "See also: SmartMap-example\n";
		std::cout << "Example: " << argv[0] << " 123,0.25,hello s=hello i=5.67,hello x=1,s=test\n";
		return 1;
	}

	testInits<drain::Variable>();
	testInits<drain::FlexibleVariable>();

	/*
	drain::Variable v1(typeid(int));
	testAssignments(v1);
	std::cout << '\n';
	drain::Variable v2(typeid(double));
	testAssignments(v2);
	std::cout << '\n';
	*/

	testAssignmentsSuper(true);
	testAssignmentsSuper(123);
	testAssignmentsSuper(1.23456);
	testAssignmentsSuper(std::string("789  C++ string"));

	std::unordered_map<std::string, std::string> m = {{"TEST", "mäki"}, {"BIKA", "bäkki"},{"TOKA","tägi"}, {"EKA", "käki"}};
	m.insert({"a", "b"});
	m.insert({"f", "c"});
	m.insert({"b", "bubba"});
	for (const auto & e: m){
		std::cout << e.first << ' '  << e.second << '\n';
	}


	return 0;
}

