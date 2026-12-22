/*

MIT License

Copyright (c) 2026 FMI Open Development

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
 *  Pseudo CAPPI (CappiOp): the quality of undetect lowered by the height of the lowest beam
 *  (parameter undetectHalfHeight).
 */

#include <cmath>
#include <cstring>
#include <iostream>

#include <drain/Log.h>
#include <drain/util/Test.h>

#include "hi5/Hi5.h"
#include "hi5/Hi5Read.h"
#include "data/DataTools.h"
#include "data/PolarODIM.h"
#include "radar/Geometry.h"
#include "product/CappiOp.h"

#include "TestData.h"

using namespace rack;

static
bool close(double x, double y, double tolerance = 1e-9){
	return std::fabs(x - y) < tolerance;
}

/// Data, quality and their metadata of a polar product.
struct Product {

	Hi5Tree h5;
	PolarODIM odim;
	PolarODIM qualityOdim;

	const drain::image::Image & data() const {
		return h5(ODIMPath("dataset1/data1/data")).data.image;
	}

	const drain::image::Image & quality() const {
		return h5(ODIMPath("dataset1/data1/quality1/data")).data.image;
	}

	void readMetadata(){
		DataTools::getAttributes(h5, ODIMPath("/dataset1/data1"), odim, true);
		DataTools::getAttributes(h5, ODIMPath("/dataset1/data1/quality1"), qualityOdim, true);
	}

};


/// Computes a pseudo CAPPI at 600 m with and without undetectHalfHeight=300 and compares them bin by bin.
/**
 *  \param encoding - product encoding, as with --encoding; empty for that of the input
 */
void checkProduct(const Hi5Tree & src, const std::string & encoding){

	const std::string label = "product (encoding '" + encoding + "'): ";

	CappiOp opOff;
	CappiOp opOn;
	opOff.setParameters("600");
	opOn.setParameters("600,undetectHalfHeight=300");
	if (!encoding.empty()){
		opOff.setEncodingRequest(encoding);
		opOn.setEncodingRequest(encoding);
	}

	Product off, on;
	opOff.processVolume(src, off.h5);
	opOn.processVolume(src, on.h5);
	off.readMetadata();
	on.readMetadata();

	const drain::image::Image & dataOff = off.data();
	const drain::image::Image & dataOn  = on.data();
	const drain::image::Image & qualityOff = off.quality();
	const drain::image::Image & qualityOn  = on.quality();

	DRAIN_TEST(label + "data not empty", expectFalse, dataOff.isEmpty());
	DRAIN_TEST(label + "quality not empty", expectFalse, qualityOff.isEmpty());
	DRAIN_TEST(label + "same geometry", expectTrue, dataOff.getGeometry() == dataOn.getGeometry());

	// Expected coefficient by range: lowest elevation of the volume, altitude above the site
	PolarODIM sweepOdim;
	double elangleLowest = 90.0;
	for (const char *path : {"/dataset1/data2", "/dataset2/data2", "/dataset3/data2"}){
		DataTools::getAttributes(src, ODIMPath(path), sweepOdim, true);
		elangleLowest = std::min(elangleLowest, sweepOdim.elangle);
	}
	const double altitude = 600.0 - sweepOdim.height;

	// Treated as undetect: the undetect code, and values that re-encoding turns into undetect:
	// at or below -32 dBZ (the undetect value of DBZH) or the lowest value of the encoding, whichever is higher.
	const double detectionThreshold = std::max(-32.0 + 0.0001, off.odim.getMin());

	size_t dataDiffers = 0;
	size_t otherQualityDiffers = 0;
	size_t undetectLowered = 0;
	size_t thresholdLowered = 0;
	size_t undetectWrong = 0;

	for (size_t i = 0; i < dataOff.getWidth(); ++i){

		const double dh = rack::Geometry::heightFromEtaBeta(drain::DEG2RAD * elangleLowest, off.odim.getGroundAngle(i)) - altitude;
		const double coeff = CappiOp::getUndetectCoeff(dh, 300.0);

		for (size_t j = 0; j < dataOff.getHeight(); ++j){

			const double value = dataOff.get<double>(i,j);
			if (value != dataOn.get<double>(i,j)){
				++dataDiffers;
			}

			const double qOff = qualityOff.get<double>(i,j);
			const double qOn  = qualityOn.get<double>(i,j);

			const bool isUndetect  = (value == off.odim.undetect);
			const bool atThreshold = !isUndetect && (value != off.odim.nodata) && (off.odim.scaleForward(value) <= detectionThreshold);

			if (!isUndetect && !atThreshold){
				if (qOff != qOn){
					++otherQualityDiffers;
				}
			}
			else if ((qOff != off.qualityOdim.nodata) && (qOff != off.qualityOdim.undetect)){
				// Rack truncates when encoding, as in putScaled()
				const double expected = std::floor(off.qualityOdim.scaleInverse(coeff * off.qualityOdim.scaleForward(qOff)));
				if (qOn != expected){
					++undetectWrong;
				}
				if (qOn < qOff){
					++(isUndetect ? undetectLowered : thresholdLowered);
				}
			}
		}
	}

	DRAIN_TEST(label + "data values unchanged", expectEqual, dataDiffers, 0);
	DRAIN_TEST(label + "quality of other bins unchanged", expectEqual, otherQualityDiffers, 0);
	DRAIN_TEST(label + "quality of undetect as expected", expectEqual, undetectWrong, 0);
	DRAIN_TEST(label + "some undetect lowered", expectTrue, undetectLowered > 1000);

	std::cerr << label << "lowered the quality of " << undetectLowered << " undetect bins and "
			<< thresholdLowered << " bins at the detection threshold (" << detectionThreshold << ")\n";

}


void run_tests(){

	// The coefficient
	DRAIN_TEST("coeff: disabled", expectEqual, CappiOp::getUndetectCoeff(500.0, 0.0), 1.0);
	DRAIN_TEST("coeff: beam at the altitude", expectEqual, CappiOp::getUndetectCoeff(0.0, 300.0), 1.0);
	DRAIN_TEST("coeff: beam below the altitude", expectEqual, CappiOp::getUndetectCoeff(-200.0, 300.0), 1.0);
	DRAIN_TEST("coeff: halved at the half height", expectTrue, close(CappiOp::getUndetectCoeff(300.0, 300.0), 0.5));
	DRAIN_TEST("coeff: 1/16 at twice the half height", expectTrue, close(CappiOp::getUndetectCoeff(600.0, 300.0), 1.0/16.0));

	// The parameter: default, setting, and copying
	CappiOp opOff;
	DRAIN_TEST("parameter: disabled by default", expectEqual, opOff.undetectHalfHeight, 0.0);

	CappiOp opOn;
	opOn.setParameters("600,undetectHalfHeight=300");
	DRAIN_TEST("parameter: set by name", expectEqual, opOn.undetectHalfHeight, 300.0);
	DRAIN_TEST("parameter: positional altitude still first", expectEqual, opOn.altitude, 600.0);

	// Note: parameters cannot be set on a copy of CappiOp, for any parameter (the copy constructor does not relink them).
	CappiOp opCopy(opOn);
	DRAIN_TEST("copy: keeps the value", expectEqual, opCopy.undetectHalfHeight, 300.0);

	// The product, from the small test volume
	Hi5Tree src;
	hi5::Reader::readFile(getTestDataFile("volume-small.h5"), src);
	DataTools::updateInternalAttributes(src); // as after reading a file in the CLI, for DataSelector

	// Input encoding (16 bits), and 8 bits as in operational use (--encoding C)
	checkProduct(src, "");
	checkProduct(src, "C");

}


int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_WARNING);
		run_tests();
		return 0;
	}

	std::cout << "Pseudo CAPPI with the quality of undetect lowered by the height of the lowest beam\n";
	std::cout << "Usage: " << argv[0] << " test\n";
	return 1;

}
