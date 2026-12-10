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
  REQUIRE: drain/{Log,TextStyleVT100}.cpp

  g+ s+ -I. drain/examples/LookUp-example.cpp drain/util/Log.cpp -o LookUp-example
  gnuplot-simple.sh lut.dat sinLutSc cosLutSc sinLut cosLut; xv out.png
 */
#include <cmath>
#include <cstring>
#include <iostream>
#include <list>
#include <vector>

#include <drain/Log.h>
#include <drain/util/LookUp.h>
#include <drain/util/Test.h>

using namespace drain;

struct functor_sin {
	inline double operator()(double x) const { return sin(x); };
};

struct functor_cos {
	inline double operator()(double x) const { return cos(x); };
};

/// Simple lookup table of function values, for comparison
template <class T=double>
class LookUp3 : public std::vector<T> {

public:

	void initialize(double (*fptr)(double), double scale=1.0, double offset=0.0){
		const size_t n = this->size();
		const double coeff = scale/static_cast<double>(this->size());
		for (size_t i = 0; i < n; ++i) {
			this->at(i) = fptr(coeff*static_cast<double>(i) + offset);
		}
	}
};

static const size_t N = 4800;

/// Checks the accuracy of lookup tables
void run_tests(){

	const FunctorLookUp<signed short, functor_cos> cosLU(N, 1.0, 2.0*M_PI);
	const FunctorLookUp<signed short, functor_sin> sinLU(N, 1.0, 2.0*M_PI);

	DRAIN_TEST("size", expectEqual, sinLU.size(), N);

	// Values are stored as scaled integers; getScaled() returns the original scale
	double maxErrorSin = 0.0;
	double maxErrorCos = 0.0;
	for (size_t i = 0; i < N; ++i){
		const double x = 2.0*M_PI * static_cast<double>(i) / static_cast<double>(N);
		maxErrorSin = std::max(maxErrorSin, std::fabs(sinLU.getScaled(i) - std::sin(x)));
		maxErrorCos = std::max(maxErrorCos, std::fabs(cosLU.getScaled(i) - std::cos(x)));
	}
	DRAIN_TEST("sin: max error of the table", expectTrue, maxErrorSin < 1e-3);
	DRAIN_TEST("cos: max error of the table", expectTrue, maxErrorCos < 1e-3);

	DRAIN_TEST("sin(0)", expectTrue, std::fabs(sinLU.getScaled(0)) < 1e-3);
	DRAIN_TEST("cos(0)", expectTrue, std::fabs(cosLU.getScaled(0) - 1.0) < 1e-3);
	DRAIN_TEST("sin(pi/2)", expectTrue, std::fabs(sinLU.getScaled(N/4) - 1.0) < 1e-3);
	DRAIN_TEST("cos(pi)", expectTrue, std::fabs(cosLU.getScaled(N/2) + 1.0) < 1e-3);

	LookUp3<double> sin2;
	sin2.resize(N);
	sin2.initialize(std::sin, 2.0*M_PI);
	DRAIN_TEST("plain table: sin(pi/2)", expectTrue, std::fabs(sin2[N/4] - 1.0) < 1e-9);
	DRAIN_TEST("plain table: sin(pi)", expectTrue, std::fabs(sin2[N/2]) < 1e-9);
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	const FunctorLookUp<signed short, functor_cos> cosLU(N, 1.0, 2.0*M_PI);
	const FunctorLookUp<signed short, functor_sin> sinLU(N, 1.0, 2.0*M_PI);

	std::cout << "index\tsin cos (scaled), sin cos (stored values / 100000)\n";
	for (size_t i = 0; i < N; i += 64) {
		std::cout << i << '\t';
		std::cout << sinLU.getScaled(i) << ' ';
		std::cout << cosLU.getScaled(i) << ' ';
		std::cout << sinLU[i]/100000.0 << ' ';
		std::cout << cosLU[i]/100000.0 << '\n';
	}

	return 0;
}
