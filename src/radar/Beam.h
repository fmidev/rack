/*

MIT License

Copyright (c) 2017 FMI Open Development / Markus Peura, first.last@fmi.fi

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

 */
/*
Part of Rack development has been done in the BALTRAD projects part-financed
by the European Union (European Regional Development Fund and European
Neighbourhood Partnership Instrument, Baltic Sea Region Programme 2007-2013)
 */
#ifndef RACK_RADAR_BEAM
#define RACK_RADAR_BEAM

//
#include <math.h>

#include <drain/util/Units.h> // RAD2DEG



namespace rack {


class Beam {

public:

	inline
	Beam(double widthDeg = 1.0){
		setBeamWidthDeg(widthDeg);
	}

	inline
	Beam(const Beam & b){
		setBeamWidthDeg(b.getWidthDeg());
	}



	inline
	Beam & operator=(const double & widthDeg){
		setBeamWidthDeg(widthDeg);
		return *this;
	}

	/// Set beam width in degrees.
	void setBeamWidthDeg(double width);
	/*
	inline
	void setBeamWidthDeg(double width){
		this->width  = width;
		this->scaledCoeff = Beam::coeff/(width * width);
	}
	*/

	/// Set beam width in radians.
	inline
	void setBeamWidthRad(double width){
		setBeamWidthDeg(width * drain::RAD2DEG);
	}


	/// Gaussian beam power
	/**
	 * 	\param d - deviation from beam center in degrees
	 *  \return relative (normalized) beam power: 0 in the center (d=0.0) and 0.5 when d = +/-0.5*width
	 */
	double getBeamPowerDeg(double d) const;

	/// Gaussian beam power
	/**
	 * 	\param d - deviation from beam center in radians
	 *  \return relative (normalized) beam power
	 */
	inline
	double getBeamPowerRad(double d) const {
		return getBeamPowerDeg(drain::RAD2DEG * d);
	}

	/// Return beam width in radians.
	double getWidthDeg() const {
		return width;
	}

	/// Return beam width in radians.
	double getWidthRad() const {
		return drain::DEG2RAD*width;
	}

	/** Fuzzy alternatives for fast computation.
	 *  Note: seldom needed, unless computed in the innermost loop.
	 */

	// A fuzzy beam power model, with +/- 0.1 degree beam "width".
	// drain::FuzzyBell<double>  fuzzyBell;

	// A fuzzy beam power model, with +/- 0.1 degree beam "width".
	// drain::FuzzyBell2<double> fuzzyBell2;
	//drain::FuzzyBell<double> beamPower:

protected:

	/// Coeff for getBeamPowerDeg()
	// Returns 0 in the center (d=0.0) and 0.5 when d = +/-0.5*width
	// e^x = ½ => x = ln(1/2) = - ln(2)
	// e^(-x²) = ½ => -x = ln(1/sqrt(2)) = -ln(sqrt2) =
	// x = ln(sqrt2)
	// static
	// const double coeff; // = 4.0 * log(sqrt(2.0)); // 4 = 2*2 for (1/(½width))²


	/// Beam width in degrees.
	double width;

	/// Beam width (degrees) squared.
	//  double width2;
	double scaledCoeff;


};


} // ::rack


#endif

// Rack
