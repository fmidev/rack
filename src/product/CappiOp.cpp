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
#include <algorithm>
#include <cmath>
#include <limits>

#include "CappiOp.h"
// #include <drain/image/File.h>

#include <drain/util/Fuzzy.h>
#include <drain/util/Geo.h>
#include <drain/image/FilePng.h>

//#include "data/Conversion.h"
#include "radar/Constants.h"


namespace rack
{

using namespace drain::image;


// r = radians
/*
double CappiOp::beamPowerGauss(double r) const {
	// e^x = ½ => x = ln(1/2) = - ln(2)
	// e^(-x²) = ½ => -x = ln(1/sqrt(2)) = -ln(sqrt2) =
	//x = ln(sqrt2)
	const double coeff = log(sqrt(2.0));
	double b = drain::DEG2RAD*beam.width;
	return exp(- (r*r) * coeff/(b*b));

	//return exp(- (d*d) * coeff/(width*width));

}
*/
CappiOp::CappiOp(double altitude, bool aboveSeaLevel, double beamWidth, double weightMin, std::string accumulationMethod) :
	CumulativeProductOp(__FUNCTION__, "Constant-altitude planar position indicator", accumulationMethod)
{

	parameters.link("altitude", this->altitude = altitude, "metres");
	parameters.link("aboveSeaLevel", this->aboveSeaLevel = aboveSeaLevel);
	//parameters.link("beamWidth", this->beam.width = beamWidth, "deg"); //"virtual beam width");
	parameters.link("beamWidth", this->beamWidth = beamWidth, "deg"); //"virtual beam width");
	parameters.link("weightMin", this->weightMin = weightMin, "-0.1|0...1");
	parameters.link("accumulationMethod", this->accumulationMethod = accumulationMethod, "string");
	parameters.link("height", this->COMPUTE_HGHT = false, "true|false");
	parameters.link("undetectHalfHeight", this->undetectHalfHeight = 0.0, "metres");
	//parameters.link("weightExponent", this->weightExponent = weightExponent, "scalar");

	//dataSelector.setQuantities("^DBZH$");
	dataSelector.setQuantities("DBZH:DBZHC:DBZ:DBZV");
	// NOTE: caused problems with some BALTRAD radars
	//dataSelector.setPrf(DataSelector::Prf::SINGLE);
	dataSelector.setPrf(DataSelector::Prf::ANY);

	odim.product  = "PCAPPI";
	odim.type = "";
	//odim.quantity = "DBZH"; // <- NOTE: only a default, for palette automagics?
	odim.quantity = ""; // <- NOTE: only a default, for palette automagics?

};

CappiOp::CappiOp(const CappiOp &op) : CumulativeProductOp(op), altitude(op.altitude), beamWidth(op.beamWidth), weightMin(op.weightMin), undetectHalfHeight(op.undetectHalfHeight) {
	// parameters.copyStruct(op.getParameters(), op, *this);
};


void CappiOp::processData(const Data<PolarSrc> & sweep, RadarAccumulator<Accumulator,PolarODIM> & accumulator) const {

	drain::Logger mout(__FILE__, __FUNCTION__);

	// mout.debug3("start");
	mout.debug3((const drain::image::Accumulator &) accumulator );

	if (sweep.data.isEmpty()){
		mout.fail("data is empty " );
		return;
	}

	/* For pseudoCappi
	drain::Range<double> elangleRange;
	elangleRange.set(+90.0, -90.0);
	for (double e : accumulator.odim.angles){
		elangleRange.min = std::min(elangleRange.min, e);
		elangleRange.max = std::min(elangleRange.max, e);
	}
	*/

	const PlainData<PolarSrc> & sweepQuality = sweep.getQualityData();

	const bool USE_QUALITY = ! sweepQuality.data.isEmpty();

	mout.debug("Elangle: " ,  sweep.odim.elangle );

	mout.debug("Using quality data: " , USE_QUALITY );


	double altitudeFinal;

	if (aboveSeaLevel){
		altitudeFinal = altitude - sweep.odim.height; // radar site height
		if (altitudeFinal < 0.0){
			mout.note("requested altitude (", altitude, "m ASL) below radar, using site height (", sweep.odim.height, "m ASL).");
			altitudeFinal = 0.0;
		}
	}
	else {
		altitudeFinal = altitude;
		if (altitudeFinal < 0.0){
			mout.warn("requested altitude (", altitude, ") less than 0m, using 0m.");
			altitudeFinal = 0.0;
		}
		mout.debug("altitude relative to radar: ", DRAIN_LOG(altitudeFinal), ", radar: ", DRAIN_LOG(sweep.odim.height));
	}

	mout.debug("Freezing level: " , sweep.odim.freeze );

	// In this context decoding only, ie form bytevalues to physical values.
	DataCoder coder(sweep.odim, sweepQuality.odim);

	// Optional! Used only if height=true (odim.quantity=HGHT)
	// DataCoder heightCoder(odim, sweepQuality.odim);
	// mout.attention("heightCoder: ", accumulator.odim);
	//mout.attention("heightCoder: ", accumulator.odim);
	// DataCoder heightCoder(accumulator.odim, sweepQuality.odim);
	// mout.experimental("hey");

	if (!COMPUTE_HGHT){
		mout.debug("decoder: ", (const drain::BeanLike &)(coder));
	}
	else {
		// mout.experimental("hey");
		//mout.experimental("height [HGHT] decoder: ", (const drain::BeanLike &)(heightCoder));
	}

	// Elevation angle
	const double eta = sweep.odim.getElangleR();

	/// Ground angle
	double beta;

	/// Elevation angle of a bin.
	double etaBin;

	// Bin distance along the beam.
	double binDistance;

	// Source value coordinate?
	size_t iSweep;
	int t; // test

	// Source y coordinate?
	size_t jSweep;

	/// Measurement, encoded
	double value;

	/// Beam weight
	double beamWeight; // 0.0...1.0;

	/// Prevent bell curve falling under a limit
	const double beamWeightMin = (this->weightMin < 0.0) ? -this->weightMin : 0.0;

	// double finalWeight
	// A fuzzy beam power model, with +/- 0.1 degree beam "width".
	// drain::FuzzyBell<double> beamPower(0.0, beamWidth*drain::DEG2RAD, 1.0);

	/// Measurement weight (quality)
	double w;

	/// Direct pixel address in the accumulation arrey.
	size_t address;

	// std::cerr << "coeff: "<< -log(sqrt(2.0)) << '\n';
	const Beam beam(beamWidth);

	for (size_t i = 0; i < accumulator.accArray.getWidth(); ++i) {

		// Ground angle
		beta = accumulator.odim.getGroundAngle(i); // (static_cast<double>(i)+0.5) * accumulator.rscale / EARTH_RADIUS_43;

		// Virtual elevation angle of the bin
		etaBin = Geometry::etaFromBetaH(beta, altitudeFinal);

		//beamWeight = 1.0;
		// if ((i&16) == 0)
		//	beamWeight = beamPower( etaBin - eta );
		//else

		beamWeight = beam.getBeamPowerRad(etaBin - eta);
		//beamWeight = beamPowerGauss(etaBin - eta);

		//if ((!pseudo) && (beamWeight < weightMin))
		if (beamWeight < weightMin)
			continue;
		// Prevent bell curve falling neglible
		beamWeight = std::max(beamWeightMin, beamWeight);

		binDistance = Geometry::beamFromEtaBeta(eta, beta);
		if (binDistance < sweep.odim.rstart)
			continue;

		t = sweep.odim.getBinIndex(binDistance);
		if (t < 0) // unneeded test? Was tested equivalently above already?
			continue;

		iSweep = static_cast<size_t>(t);
		if (iSweep >= sweep.odim.area.width)
			continue;

		//std::cerr << "cappi " << sweep.odim.elangle << '\t' << (etaBin*drain::RAD2DEG) << '\t' << '>' << ' ' << beamWeight << '\n';
		/*
		if ((i&16) == 0){
			if (beamWeight>beamWeightMin)
				mout.attention(sweep.odim.elangle, ":\t", i, '\t', etaBin, "\t -> ", beamWeight);
		}
		*/

		// TODO: derive iStart and iEnd instead.
		//if ((binDistance >= sweep.odim.rstart) && (iSweep < sweep.odim.geometry.width)){

		if (!COMPUTE_HGHT){


			for (size_t j = 0; j < accumulator.accArray.getHeight(); ++j) {

				jSweep = (j * sweep.odim.area.height) / accumulator.accArray.getHeight();

				value = sweep.data.get<double>(iSweep, jSweep);

				/*
				if (value == sweep.odim.nodata){
					continue;
				}
				*/
				// if (i==j) std::cerr << "cappi w0=" << weight << "(" << value << ") => ";

				if (USE_QUALITY){
					w = sweepQuality.data.get<double>(iSweep,jSweep);
					if (!coder.decode(value, w))
						continue;
					w = beamWeight * w;
				}
				else {
					if (value == sweep.odim.undetect){
						w = beamWeight * DataCoder::undetectQualityCoeff; //converter.undetectQualityCoeff;
					}
					else {
						w = beamWeight;
					}
					/*
					else if (value == sweep.odim.nodata){
						continue;
					}
					else {
						value  = sweep.odim.scaleForward(value);
						w = beamWeight;
					}
					*/
					if (!coder.decode(value))
						continue;

				}

				address = accumulator.accArray.data.address(i,j);
				accumulator.add(address, value, w);
				// accumulator.add(address, value, 10.0);
				// accumulator.add(address, 12.5, w);
				// accumulator.add(address, value, 1.0);

			}

		}
		else { // EXPERIMENTAL

			// double d = accumulator.odim.getBinDistance(i);
			// double height = Geometry::heightFromEtaGround(sweep.odim.getElangleR(), d);
			double height = Geometry::heightFromEtaBeta(sweep.odim.getElangleR(), beta);

			mout.experimental<LOG_DEBUG>("Computed HGHT:", height);

			for (size_t j = 0; j < accumulator.accArray.getHeight(); ++j) {

				jSweep = (j * sweep.odim.area.height) / accumulator.accArray.getHeight();

				value = sweep.data.get<double>(iSweep, jSweep);

				// if (i==j) std::cerr << "cappi w0=" << weight << "(" << value << ") => ";
				if (value == sweep.odim.nodata){
					continue;
				}

				if (USE_QUALITY){
					w = sweepQuality.data.get<double>(iSweep,jSweep);
					// if (!heightCoder.decode(value, w))
					//	continue;
					if (!coder.decode(value, w))
						continue; // unchecked code
					w = beamWeight * w;
				}
				else {
					if (value == sweep.odim.undetect){
						w = beamWeight * DataCoder::undetectQualityCoeff; //converter.undetectQualityCoeff;
					}
					else {
						w = beamWeight;
					}
					//if (!heightCoder.decode(value))
					//	continue;

				}

				address = accumulator.accArray.data.address(i,j);
				accumulator.add(address, value, w);
				// accumulator.add(address, height, w);
			}
		}
	}

	// mout.special<LOG_WARNING>(DRAIN_LOG(COMPUTE_HGHT));
	// mout.special<LOG_WARNING>(DRAIN_LOG(USE_QUALITY));

	/*
	std::stringstream filename;
	filename << "sweep-" << sweep.odim.elangle << ".png";
	drain::image::FilePng::write(sweep.data, filename.str());
	drain::image::FilePng::write(accumulator.data, "acc.png");
	*/
}


double CappiOp::getUndetectCoeff(double dh, double halfHeight){
	if ((dh <= 0.0) || (halfHeight <= 0.0)){
		return 1.0;
	}
	const double x = dh / halfHeight;
	return pow(2.0, -x*x);
}


void CappiOp::computeSingleProduct(const DataSetMap<PolarSrc> & srcSweeps, DataSet<PolarDst> & dstProduct) const {

	CumulativeProductOp::computeSingleProduct(srcSweeps, dstProduct);

	if ((undetectHalfHeight > 0.0) && !COMPUTE_HGHT){
		gateUndetectQuality(srcSweeps, dstProduct);
	}

}


void CappiOp::gateUndetectQuality(const DataSetMap<PolarSrc> & srcSweeps, DataSet<PolarDst> & dstProduct) const {

	drain::Logger mout(__FILE__, __FUNCTION__);

	if (srcSweeps.empty()){
		return; // CumulativeProductOp::computeSingleProduct() has warned already.
	}

	// The product data, found as in CumulativeProductOp::computeSingleProduct()
	const Data<PolarSrc> & srcData = srcSweeps.begin()->second.getData(dataSelector.getQuantitySelector());
	Data<PolarDst> & dstData = dstProduct.getData(getOutputQuantity(srcData.odim.quantity));
	PlainData<PolarDst> & dstQuality = dstData.getQualityData();

	if (dstData.data.isEmpty() || dstQuality.data.isEmpty() || dstData.odim.angles.empty()){
		mout.warn("no product data, quality or elevation angles: undetectHalfHeight=", undetectHalfHeight, " not applied");
		return;
	}

	// Elevation angles of the sweeps actually used, collected by CumulativeProductOp::computeSingleProduct()
	const double elangleLowest = *std::min_element(dstData.odim.angles.begin(), dstData.odim.angles.end());
	const double etaLowest = drain::DEG2RAD * elangleLowest;

	// Altitude above the radar site, as in processData()
	double altitudeFinal = aboveSeaLevel ? (altitude - srcData.odim.height) : altitude;
	altitudeFinal = std::max(0.0, altitudeFinal);

	mout.info("lowering the quality of undetect by the height of the lowest beam (", elangleLowest, " deg) above ",
			altitudeFinal, " m: undetectHalfHeight=", undetectHalfHeight, " m");

	// Bins treated as undetect: the undetect code, and values at or below the detection threshold
	// that DataCoder::encode() uses. Re-encoding (e.g. in Cartesian conversion) turns the latter
	// into undetect; with 8-bit DBZH (gain 0.5, offset -32) this is the lowest code above undetect,
	// produced where the sweep average is dominated by undetect.
	const DataCoder coder(dstData.odim, dstQuality.odim);
	const double detectionThreshold = coder.getParameters().get("detectionThreshold", -std::numeric_limits<double>::max());

	const double undetect = dstData.odim.undetect;
	const double nodata   = dstData.odim.nodata;
	const double qualityNodata   = dstQuality.odim.nodata;
	const double qualityUndetect = dstQuality.odim.undetect;

	for (size_t i = 0; i < dstData.data.getWidth(); ++i) {

		const double dh = Geometry::heightFromEtaBeta(etaLowest, dstData.odim.getGroundAngle(i)) - altitudeFinal;
		const double coeff = getUndetectCoeff(dh, undetectHalfHeight);
		if (coeff == 1.0){
			continue;
		}

		for (size_t j = 0; j < dstData.data.getHeight(); ++j) {

			const double value = dstData.data.get<double>(i,j);
			if (value == nodata){
				continue;
			}
			if ((value != undetect) && (dstData.odim.scaleForward(value) > detectionThreshold)){
				continue;
			}

			const double q = dstQuality.data.get<double>(i,j);
			if ((q == qualityNodata) || (q == qualityUndetect)){
				continue;
			}

			dstQuality.data.putScaled(i, j, coeff * dstQuality.data.getScaled(i,j));
		}
	}

}

}

// Rack
