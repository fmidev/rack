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
   // ,VariableBase
   REQUIRE: drain/util/BeanLike.cpp

  gnuplot-simple.sh fuzzy.dat; xv out.png

   SEE ALSO: FunctorBank-example
 */
#include <iostream>
#include <stdlib.h>
#include <sstream>
#include <list>
#include <map>

#include <drain/util/Fuzzy.h>

using namespace std;
using namespace drain;


// SEE ALSO: FunctorBank-example which has a general-purpose container for using functors.

int main(int argc, char **argv){

	double location  = 0.01;
	double width = 0.51;
	double scale = 1.0;
	double bias = 0.0;

	stringstream sstr;

	switch (argc) {
	case 5:
		sstr << argv[4];
		sstr >> bias;
		sstr.clear();
		// no break
	case 4:
		sstr << argv[3];
		sstr >> scale;
		sstr.clear();
		// no break
	case 3:
		sstr << argv[2];
		sstr >> width;
		sstr.clear();
		// no break
	case 2:
		sstr << argv[1];
		sstr >> location;
		//sstr.clear();
		break;
	default:
		cerr << "Fuzzy function demo" << endl;
		cerr << "Usage:   " << argv[0] << " <location> <width> [<scale> [<bias>]] " << endl;
		cerr << "Example: " << argv[0] << ' ' << location << ' ' << width << " > fuzzy.dat" << endl;
		return 1;

	}

	cerr << "# Params: location=" << location << ", width=" << width << endl;

	struct FuzzifierMap : public map<string, Fuzzifier<double> &>{
		inline
		void add(Fuzzifier<double> & f){  // , const string & label = ""
			if (f.isInversed())
				insert(FuzzifierMap::value_type(f.getName()+"Inv", f));
			else
				insert(FuzzifierMap::value_type(f.getName(), f));
		}
	};
	FuzzifierMap fuzzies;

	/// Polygonal
	//  Threshold-like
	FuzzyStep<double> step(location-width, location+width);
	fuzzies.add(step);

	FuzzyStep<double> stepInv(location+width, location-width);
	fuzzies.add(stepInv);

	//  Peak-like
	FuzzyTriangle<double> triangle(location - width, location, location + 2.0*width);
	fuzzies.add(triangle);
	FuzzyTriangle<double> triangleInv(location + 2.0*width, location, location - width);
	fuzzies.add(triangleInv);

	/// Smooth
	//  Threshold-like
	FuzzyStepsoid<double> stepsoid(location, width/2.0);
	fuzzies.add(stepsoid);
	FuzzyStepsoid<double> stepsoidInv(location, -width/2.0);
	fuzzies.add(stepsoidInv);
	FuzzySigmoid<double> sigmoid(location, width/2.0);
	fuzzies.add(sigmoid);
	FuzzySigmoid<double> sigmoidInv(location, -width/2.0);
	fuzzies.add(sigmoidInv);

	//  Peak-like
	FuzzyBell<double> bell(location, width/2.0);
	fuzzies.add(bell);
	FuzzyBell<double> bellInv(location, -width/2.0);
	fuzzies.add(bellInv);
	FuzzyBell2<double> bell2(location, width/2.0);
	fuzzies.add(bell2);
	FuzzyBell2<double> bell2Inv(location, -width/2.0);
	fuzzies.add(bell2Inv);


	cout << "# x\t";
	for (FuzzifierMap::iterator it = fuzzies.begin(); it != fuzzies.end(); ++it){
		cout << it->first.substr(5) << '\t'; // Skip leading 'Fuzzy'
		it->second.setScale(scale, bias);
		// it->second.scale = ;
		// it->second.bias = ;
		it->second.updateBean(); // needed?
	}
	cout << '\n';
	//cout << "# x # step\t stepInv\t triangle\t stepsoid\t stepsoidInv\t peak\t peakInv \n";

	const unsigned int N=100;
	const double scaleX = 1.0/static_cast<double>(N);
	double x;
	for (int i=-200; i<200; ++i){
		x = scaleX*static_cast<double>(i);
		cout << x << '\t';
		for (FuzzifierMap::const_iterator it = fuzzies.begin(); it != fuzzies.end(); ++it){
			cout << (it->second)(x) << '\t';
		}
		cout << '\n';
	}




}
