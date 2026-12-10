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
int main(int argc, char **argv){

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

