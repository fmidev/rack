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
#ifndef DISTANCEMODEL_EXP_H_
#define DISTANCEMODEL_EXP_H_



#include <math.h>

#include "DistanceModel.h"


namespace drain
{

namespace image
{

/// Exponentially decreasing intensities.
/**
 *  The radius \f$ r \f$ is given so that it matches the radius of the linear model: the linear model reaches zero at \f$ r \f$
 *  and has the value 0.5 at \f$ r/2 \f$ (the "half-width"). Correspondingly, the exponential model has the value 0.5 at the
 *  distance \f$ r/2 \f$, that is, the decay per pixel is
 *  \f$ a = 2^{-2/r} \f$ and the value at distance \f$ d \f$ is \f$ a^d = 2^{-2d/r} \f$ .
 *  (Hence, the half-life is \f$ r/2 \f$ , not \f$ r \f$ . Unlike in the linear model, the value never reaches zero.)
 *
 *  In diagonal directions, the decay is computed from the logarithms of the horizontal and vertical decays:
 *  \f$ c(d_x,d_y) = \exp\left( -\sqrt{ (d_x \ln a_h)^2 + (d_y \ln a_v)^2 } \right) \f$
 *  which equals \f$ a^{\sqrt{d_x^2 + d_y^2}} \f$ if \f$ a_h = a_v = a \f$ , that is,
 *  the decay depends on the Euclidean distance.
 *
 *  Special radii: negative = infinite (no decay, \f$ a = 1 \f$ ), zero = peak (no spreading, \f$ a = 0 \f$ ).
 */
class DistanceModelExponential : public DistanceModel {

public:

	DistanceModelExponential() : DistanceModel(__FUNCTION__, "Exponentially decreasing intensities. Set half-decay radii."){
		setRadius(horzRadius.forward, vertRadius.forward);
	};

	void setRadius(float horz, float vert = nan_f, float horzLeft = nan_f, float vertUp = nan_f);

	/// \see DistanceModel::setDecrement()
	void setDecrement(float horz, float vert = nan_f, float horzRight = nan_f, float vertUp = nan_f);

	virtual
	DistanceElement getElement(short dx, short dy, bool forward=true) const;

	// NEW
	virtual inline
	float decrease(float value, float coeff) const {
		return value * coeff;
	};

protected:

	float radius2Dec(float r, float rDefault = -1.0) const;

	float checkDec(float d, float dDefault = 0.75) const;

};


//DRAIN_TYPENAME(DistanceModelExponential);

}

DRAIN_TYPENAME(image::DistanceModelExponential);

}
	
#endif


// Drain
