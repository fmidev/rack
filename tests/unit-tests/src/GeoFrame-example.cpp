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

 REQUIRE: drain/util/{Log,Geo,Proj6,Projector,Sprinter,StringTools,TextStyleVT100,Units}.cpp
 REQUIRE: drain/image/GeoFrame.cpp
 LIBS: -lproj

 */
//#include <cmath>
#include <iostream>
#include <cassert>
#include <sstream>
//#include <proj_api.h>
#include <proj.h>

// #include <drain/Log.h>
//#include <drain/util/Point.h>
#include <drain/image/GeoFrame.h>
#include <drain/util/Proj6.h>
#include <drain/util/Test.h>
#include <cmath>
#include <cstring>
//#include <drain/util/Sprinter.h>

using namespace std;
using namespace drain;
using namespace drain::image;

inline bool near(double a, double b, double tolerance = 1e-3){
	return std::fabs(a - b) <= tolerance;
}

void run_tests(){

	GeoFrame frame1;
	DRAIN_TEST("new frame: projection not set", expectFalse, frame1.projectionIsSet());
	DRAIN_TEST("new frame: geometry not set", expectFalse, frame1.geometryIsSet());
	DRAIN_TEST("new frame: bbox not set", expectFalse, frame1.bboxIsSet());
	DRAIN_TEST("new frame: not defined", expectFalse, frame1.isDefined());

	frame1.setProjectionEPSG(4367);
	DRAIN_TEST("EPSG 4367: code", expectEqual, frame1.getEPSG(), 4367);
	DRAIN_TEST("EPSG 4367: proj string", expectEqual, frame1.getProjStr(), "+proj=longlat +ellps=GRS80 +no_defs");
	DRAIN_TEST("EPSG 4367: projection set", expectTrue, frame1.projectionIsSet());

	frame1.setBoundingBox(20.0,60.0,30.0,70.0);
	DRAIN_TEST("bbox (deg) as given", expectTrue, frame1.getBoundingBoxDeg() == drain::Rectangle<double>(20.0,60.0,30.0,70.0));

	frame1.setGeometry(640,800);
	DRAIN_TEST("geometry: width", expectEqual, frame1.getFrameWidth(), 640);
	DRAIN_TEST("geometry: height", expectEqual, frame1.getFrameHeight(), 800);

	frame1.setProjectionEPSG(3067);
	frame1.setBoundingBox(20.0,60.0,30.0,70.0);
	DRAIN_TEST("EPSG 3067: code", expectEqual, frame1.getEPSG(), 3067);
	DRAIN_TEST("EPSG 3067: proj string", expectEqual, frame1.getProjStr(), "+proj=utm +zone=35 +ellps=GRS80 +no_defs");
	DRAIN_TEST("EPSG 3067: bbox (deg) kept", expectTrue, frame1.getBoundingBoxDeg() == drain::Rectangle<double>(20.0,60.0,30.0,70.0));
	DRAIN_TEST("defined", expectTrue, frame1.isDefined());

	// Native (projected) bounding box, metres
	const drain::Rectangle<double> & nat = frame1.getBoundingBoxNat();
	DRAIN_TEST("native bbox: x min", expectTrue, near(nat.lowerLeft.x,  110043.2987));
	DRAIN_TEST("native bbox: y min", expectTrue, near(nat.lowerLeft.y,  6672079.494));
	DRAIN_TEST("native bbox: x max", expectTrue, near(nat.upperRight.x, 614473.7147));
	DRAIN_TEST("native bbox: y max", expectTrue, near(nat.upperRight.y, 7768690.109));

	// Radians
	const drain::Rectangle<double> & rad = frame1.getBoundingBoxRad();
	DRAIN_TEST("radians: lon min", expectTrue, near(rad.lowerLeft.x,  20.0*M_PI/180.0, 1e-9));
	DRAIN_TEST("radians: lat max", expectTrue, near(rad.upperRight.y, 70.0*M_PI/180.0, 1e-9));

	DRAIN_TEST("x scale (pixels/metre)", expectTrue, near(frame1.getXScale(), 788.1725251, 1e-4));
	DRAIN_TEST("y scale (pixels/metre)", expectTrue, near(frame1.getYScale(), 1370.763268, 1e-4));

	// Projections
	const Proj6 & proj6 = frame1.getProj();
	Point2D<double> pDeg = {21.0, 61.0};
	Point2D<double> p;
	proj6.projectFwd(pDeg, p);
	DRAIN_TEST("projectFwd: x", expectTrue, near(p.x, 175799.8493));
	DRAIN_TEST("projectFwd: y", expectTrue, near(p.y, 6777654.093));
	Point2D<double> back;
	proj6.projectInv(p, back);
	DRAIN_TEST("projectInv: lon", expectTrue, near(back.x, 21.0, 1e-7));
	DRAIN_TEST("projectInv: lat", expectTrue, near(back.y, 61.0, 1e-7));

	// Coordinates to pixels
	Point2D<int> pix;
	frame1.deg2pix(Point2D<double>(25.0, 65.0), pix);
	DRAIN_TEST("deg2pix: i", expectEqual, pix.x, 375);
	DRAIN_TEST("deg2pix: j", expectEqual, pix.y, 407);

	frame1.reset();
	DRAIN_TEST("reset: projection not set", expectFalse, frame1.projectionIsSet());
	DRAIN_TEST("reset: not defined", expectFalse, frame1.isDefined());
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	//const PJ_INFO & pj_info = proj_info();
	//std::cerr << drain::TypeName<PJ_INFO>::str() << ' ' << sizeof(PJ_INFO) << std::endl;
	// drain::getLog().setVerbosity(LOG_INFO);
	// PJ_CONTEXT * projCtx = proj_context_create();

	GeoFrame frame1;

	frame1.setProjectionEPSG(4367);
	std::cerr << frame1 << std::endl;
	assert(frame1.getEPSG() == 4367);
	assert(frame1.getProjStr() == "+proj=longlat +ellps=GRS80 +no_defs");
	// std::cerr << frame1.projGeo2Native << std::endl;


	frame1.setBoundingBox(20.0,60.0,30.0,70.0);
	std::cerr << frame1 << std::endl;
	assert(frame1.getBoundingBoxDeg() == drain::Rectangle<double>(20.0,60.0,30.0,70.0));
	// std::cerr << frame1.getProjStr() << std::endl;
	// std::cerr << frame1.getBoundingBoxDeg() << std::endl;
	// std::cerr << frame1.getBoundingBoxNat() << std::endl;
	// std::cerr << frame1.getBoundingBoxRad() << std::endl;

	frame1.setGeometry(640,800);
	frame1.setProjectionEPSG(3067);
	frame1.getProj().dst.info(std::cerr);
	frame1.setBoundingBox(20.0,60.0,30.0,70.0);
	//frame1.setProjection("+proj=utm +zone=35 +ellps=GRS80 +no_defs");
	// frame1.getProj().dst.info(std::cerr);
	std::cerr << frame1 << std::endl;
	std::cerr << frame1.getProjStr() << std::endl;
	assert(frame1.getEPSG() == 3067);
	assert(frame1.getBoundingBoxDeg() == drain::Rectangle<double>(20.0,60.0,30.0,70.0));
	// assert(frame1.getBoundingBoxDeg() == {20.0,60.0,30.0,70.0});
	// frame1.setBoundingBoxD();
	// frame1.setBoundingBoxNat();
	const Proj6 & proj6 = frame1.getProj();
	Point2D<double> pDeg;
	pDeg = {21.0,61.0};
	Point2D<double> p;
	p = {21.0,61.0};
	proj6.projectFwd(p, pDeg);
	//proj6.projectInv(frame1.getBoundingBoxDeg().lowerLeft, pDeg);
	std::cerr << "pDeg " << pDeg << std::endl;
	// std::cerr << frame1.getProjStr() << std::endl;
	// std::cerr << frame1.getBoundingBoxDeg() << std::endl;
	// std::cerr << frame1.getBoundingBoxNat() << std::endl;

	return 0;


	const char *projDefIn  = "+proj=longlat +ellps=WGS84 +datum=WGS84 +no_defs +type=crs";
	const char *projDefOut = "EPSG:3067";
	//+proj=longlat +datum=WGS84 +no_defs

	int WKT = -1;

	switch (argc) {
		case 1:
			//cerr << "C++ drain::Proj6 demo (version: "<< Proj6::getProjVersion() << ")\n";

			cerr << "Usage: cat coordinates.txt | " << argv[0] << " <projDefIn> <projDefOut> <WKT>\n";
			cerr << "Examples:\n";
			cerr << "  echo 25.0 63.1  | " << argv[0] << " '" << projDefIn << "' '" << projDefOut << "'\n";
			cerr << "  echo 25.0 63.1  | " << argv[0] << " '" << projDefIn << "' '+proj=aeqd +lon_0=25 +lat_0=60  +ellps=WGS84'\n";
			cerr << "  echo 0 1000000  | " << argv[0] << " '+proj=aeqd +lon_0=25 +lat_0=60  +ellps=WGS84' 'EPSG:4326'\n";
			cerr << "  echo 100000.0 0 | " << argv[0] << " '+proj=aeqd +lon_0=25 +lat_0=60  +ellps=WGS84 +type=crs' 'EPSG:4326' \n";
			cerr << "  echo 25.0  70.0 | " << argv[0] << " 'EPSG:4326' '+proj=aeqd +lon_0=25 +lat_0=60  +ellps=WGS84 +type=crs' \n";

			return 0;
			// no break
		case 4:
			WKT = atoi(argv[3]);
			// no break;
		case 3:
			projDefOut  = argv[2];
			// no break
		case 2:
			projDefIn = argv[1];
			break;
		default:
			cerr << "Wrong number of arguments: " << argc << endl;
			return 1;
	}


	return 0;

}
