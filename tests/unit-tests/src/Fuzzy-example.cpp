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
#include <drain/util/Test.h>
#include <cstring>
#include <cmath>

using namespace std;
using namespace drain;


// SEE ALSO: FunctorBank-example which has a general-purpose container for using functors.

/// Checks the values of the fuzzy functions at characteristic points.
template <class F>
void checkValues(const std::string & name, const F & f, std::initializer_list<std::pair<double,double> > points){
	for (const auto & p: points){
		std::stringstream title;
		title << name << '(' << p.first << ") = " << f(p.first) << " ~ " << p.second;
		DRAIN_TEST(title.str(), expectTrue, std::abs(f(p.first) - p.second) < 1e-9);
	}
}

void run_tests(){

	// Step: linear ramp from start to end
	{
		FuzzyStep<double> step(-1.0, 1.0);
		DRAIN_TEST("FuzzyStep: not inversed", expectFalse, step.isInversed());
		DRAIN_TEST("FuzzyStep: name", expectEqual, step.getName(), "FuzzyStep");
		checkValues("FuzzyStep", step, {{-2, 0}, {-1, 0}, {0, 0.5}, {1, 1}, {2, 1}});

		FuzzyStep<double> inv(1.0, -1.0);
		DRAIN_TEST("FuzzyStep reversed: inversed", expectTrue, inv.isInversed());
		checkValues("FuzzyStep reversed", inv, {{-2, 1}, {-1, 1}, {0, 0.5}, {1, 0}, {2, 0}});

		// Scale and bias: y = scale*f(x) + bias
		FuzzyStep<double> scaled(-1.0, 1.0, 2.0, 0.5);
		checkValues("FuzzyStep scale=2 bias=0.5", scaled, {{-2, 0.5}, {0, 1.5}, {2, 2.5}});
		FuzzyStep<double> scaled2(-1.0, 1.0);
		scaled2.setScale(2.0, 0.5);
		scaled2.updateBean();
		checkValues("FuzzyStep setScale()", scaled2, {{-2, 0.5}, {0, 1.5}, {2, 2.5}});
	}

	// Triangle: arguments are (start, end, peak)
	{
		FuzzyTriangle<double> tri(-1.0, 2.0, 0.5);
		checkValues("FuzzyTriangle", tri, {{-2, 0}, {-1, 0}, {-0.25, 0.5}, {0.5, 1}, {1.25, 0.5}, {2, 0}, {3, 0}});
		FuzzyTriangle<double> inv(2.0, -1.0, 0.5);
		DRAIN_TEST("FuzzyTriangle reversed: inversed", expectTrue, inv.isInversed());
		checkValues("FuzzyTriangle reversed", inv, {{-2, 1}, {-1, 1}, {-0.25, 0.5}, {0.5, 0}, {1.25, 0.5}, {2, 1}, {3, 1}});
		// Peak in the middle by default
		FuzzyTriangle<double> tri2(drain::Range<double>(-1.0, 2.0));
		checkValues("FuzzyTriangle(range)", tri2, {{-1, 0}, {0.5, 1}, {2, 0}});
	}

	// Smooth functions
	{
		FuzzyStepsoid<double> ss(0.0, 1.0);
		checkValues("FuzzyStepsoid", ss, {{-1, 0.25}, {0, 0.5}, {1, 0.75}});
		FuzzyStepsoid<double> ssi(0.0, -1.0);
		DRAIN_TEST("FuzzyStepsoid negative width: inversed", expectTrue, ssi.isInversed());
		checkValues("FuzzyStepsoid inversed", ssi, {{-1, 0.75}, {0, 0.5}, {1, 0.25}});

		// NOTE: FuzzySigmoid is an odd function with range ]-1,1[, not ]0,1[ like the others
		FuzzySigmoid<double> sg(0.0, 1.0);
		checkValues("FuzzySigmoid", sg, {{-1, -0.5}, {0, 0}, {1, 0.5}});
		FuzzySigmoid<double> sgi(0.0, -1.0);
		checkValues("FuzzySigmoid inversed", sgi, {{-1, 0.5}, {0, 0}, {1, -0.5}});

		FuzzyBell<double> bell(0.0, 1.0);
		checkValues("FuzzyBell", bell, {{-1, 0.5}, {0, 1}, {1, 0.5}});
		FuzzyBell<double> belli(0.0, -1.0);
		checkValues("FuzzyBell inversed", belli, {{-1, 0.5}, {0, 0}, {1, 0.5}});

		FuzzyBell2<double> bell2(0.0, 1.0);
		checkValues("FuzzyBell2", bell2, {{-1, 0.5}, {0, 1}, {1, 0.5}});
		FuzzyBell2<double> bell2i(0.0, -1.0);
		checkValues("FuzzyBell2 inversed", bell2i, {{-1, 0.5}, {0, 0}, {1, 0.5}});

		// Tails: Bell2 decays faster than Bell
		DRAIN_TEST("Bell2 narrower than Bell", expectTrue, bell2(10.0) < bell(10.0));
	}

	// Parameters
	{
		FuzzyStep<double> a(1.0, -1.0, 1.0, 0.0);
		// REVISED: the requested layout is honoured (earlier the keys were not quoted in the json layout, because the
		// ReferenceMap output operator, using the JavaScript layout, was called). The operator<< itself still gives JS: {position:...}
		DRAIN_TEST("getParameters (json)", expectEqual, drain::sprinter(a.getParameters(), drain::Sprinter::jsonLayout).str(), "{\"position\":[1,-1],\"scale\":1,\"bias\":0}");
		std::stringstream sstr;
		sstr << a.getParameters();
		DRAIN_TEST("getParameters (operator<<: JS layout)", expectEqual, sstr.str(), "{position:[1,-1],scale:1,bias:0}");
	}
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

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
	// REVISED: the order of the arguments of FuzzyTriangle is (start, end, peak). Earlier the peak was beyond the end,
	// which the class silently replaced with the midpoint.
	FuzzyTriangle<double> triangle(location - width, location + width, location);
	fuzzies.add(triangle);
	FuzzyTriangle<double> triangleInv(location + width, location - width, location);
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
