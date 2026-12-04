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

 REQUIRE: drain/util/{Log,Sprinter,StringTools,TextStyleVT100}.cpp
 REQUIRE: drain/util/{Proj6,Projector}.cpp
 LIBS: -lproj

 */
#include <cmath>
#include <iostream>
#include <sstream>

#include <drain/util/Proj6.h>
#include <drain/util/Test.h>

using namespace std;
using namespace drain;

void run_tests(){

	std::list<int> epsg = {3067, 3035};

	Proj6 proj;

	proj.setProjectionSrc(4326); // , drain::Projector::REMOVE_CRS
	DRAIN_TEST("Lon-lat: ", expectEqual, proj.getProjStrSrc(), "+proj=longlat +datum=WGS84 +no_defs");

	typedef drain::Point2D<double> pnt2;
	pnt2 pSrc(25,60);
	pnt2 pDst;

	proj.projectFwd(pSrc, pDst);
	DRAIN_TEST("Lon-lat: ", expectEqual, pSrc, pDst);

	// cerr << "Retrieved projStr src: " << proj.getProjStrDst() << '\n';
	// proj.setProjectionDst(projDefOut); // , drain::Projector::REMOVE_CRS
	// cerr << "Retrieved projStr dst: " << proj.getProjStrDst() << '\n';

	// Absolute difference within tolerance
	auto near = [](double a, double b, double eps){ return std::fabs(a - b) <= eps; };

	// Projector: EPSG code detection
	DRAIN_CHECK(expectEqual, Projector::extractEPSG("EPSG:3067"), 3067);
	DRAIN_CHECK(expectEqual, Projector::extractEPSG("+proj=longlat +datum=WGS84 +no_defs"), 0);

	// Source only: not yet a complete mapping
	{
		Proj6 p;
		DRAIN_TEST("Empty: not set", expectFalse, p.isSet());
		p.setProjectionSrc(4326);
		DRAIN_TEST("Src only: EPSG code", expectEqual, p.getSrc().getEPSG(), 4326);
		DRAIN_TEST("Src only: still not set", expectFalse, p.isSet());
	}

	// Lon-lat -> EPSG:3067 (ETRS-TM35FIN, UTM zone 35)
	{
		Proj6 p;
		p.setProjectionSrc(4326);
		p.setProjectionDst(3067);
		DRAIN_TEST("EPSG:3067: set", expectTrue, p.isSet());
		DRAIN_TEST("EPSG:3067: dst code", expectEqual, p.getDst().getEPSG(), 3067);
		DRAIN_TEST("EPSG:3067: dst def", expectEqual, p.getProjStrDst(), "+proj=utm +zone=35 +ellps=GRS80 +no_defs");
		DRAIN_TEST("EPSG:3067: src is lon-lat", expectTrue, p.getSrc().isLongLat());
		DRAIN_TEST("EPSG:3067: dst is not lon-lat", expectFalse, p.isLongLat());

		pnt2 src(25, 60);
		pnt2 dst;
		p.projectFwd(src, dst);
		DRAIN_TEST("EPSG:3067: fwd easting (m)",  expectTrue, near(dst.x, 388455.958,  0.01));
		DRAIN_TEST("EPSG:3067: fwd northing (m)", expectTrue, near(dst.y, 6653097.435, 0.01));

		pnt2 back;
		p.projectInv(dst, back);
		DRAIN_TEST("EPSG:3067: round trip lon", expectTrue, near(back.x, src.x, 1e-9));
		DRAIN_TEST("EPSG:3067: round trip lat", expectTrue, near(back.y, src.y, 1e-9));

		// Scalar interface
		double x2 = 0.0, y2 = 0.0;
		p.projectFwd(25.0, 60.0, x2, y2);
		DRAIN_CHECK(expectTrue, near(x2, dst.x, 1e-6) && near(y2, dst.y, 1e-6));
	}

	// Lon-lat <-> azimuthal equidistant (radar-centric) projection
	{
		Proj6 p;
		p.setProjections("+proj=longlat +datum=WGS84 +no_defs +type=crs", "+proj=aeqd +lon_0=25 +lat_0=60 +ellps=WGS84 +type=crs");
		DRAIN_TEST("AEQD: set", expectTrue, p.isSet());

		pnt2 origin(25, 60);
		p.projectFwd(origin);
		DRAIN_TEST("AEQD: center x", expectTrue, near(origin.x, 0.0, 1e-6));
		DRAIN_TEST("AEQD: center y", expectTrue, near(origin.y, 0.0, 1e-6));

		// 100 km north of the center: same longitude, latitude higher by ~0.8975 deg
		pnt2 north(0, 100000);
		p.projectInv(north);
		DRAIN_TEST("AEQD: 100 km north, lon", expectTrue, near(north.x, 25.0,    1e-9));
		DRAIN_TEST("AEQD: 100 km north, lat", expectTrue, near(north.y, 60.8975, 1e-4));
	}

}

int main(int argc, char **argv){


	if (argc == 2){
		if (strcmp(argv[1], "test") == 0){
			drain::getLog().setVerbosity(LOG_INFO);
			run_tests();
		}
		return 0;
	}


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
			cerr << "  "<< argv[0] << "test \n";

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

	Proj6 proj;
	proj.setProjectionSrc(projDefIn); // , drain::Projector::REMOVE_CRS
	cerr << "Retrieved projStr src: " << proj.getProjStrDst() << '\n';
	proj.setProjectionDst(projDefOut); // , drain::Projector::REMOVE_CRS
	cerr << "Retrieved projStr dst: " << proj.getProjStrDst() << '\n';
	//cerr << "Is longLat: " << std::flush;
	//cerr << (proj.isLongLat()?"YES":"NO") << std::endl;

	//cerr << "Debug:\n";
	proj.debug(cerr, WKT);
	//cerr << "End debug\n";


	typedef drain::Point2D<double> pnt2;
	pnt2 point;



	while (!cin.eof()){
		cin >> point.x >> point.y;
		if (cin.eof())
			return 0;

		cout  << "Input: " << (point.x) << " E \t" << (point.y) << " N\n";
		proj.projectFwd(point);
		cout  << "Fwd:   " << (point.x) << " E \t" << (point.y) << " N\n";
		proj.projectInv(point);
		cout  << "Inv:   " << (point.x) << " E \t" << (point.y) << " N\n";
		cout << endl;
	}


	// proj_context_destroy(projCtx);

	return 0;

}

// Standard
/*
PJ *P = proj_create_crs_to_crs(0, proj.getProjectionSrc().c_str(), proj.getProjectionDst().c_str(), 0);
if (P == nullptr){
	cerr << "Error...\n";
	return 1;
}
PJ_COORD coord;
PJ_COORD coord2;
const double r2d = 180.0/M_PI;
const double d2r = M_PI/180.0;
*/

//proj_trans(P, PJ_DIRECTION::PJ_FWD, coord);
/**
 *		double PJ_LP.lam - Longitude. Lambda.
 *		double PJ_LP.phi - Latitude. Phi.
 *
proj_trans_generic (
    P, PJ_INV,
    &(survey[0].x), stride, 345,  //  We have 345 eastings  /
    &(survey[0].y), stride, 345,  //  ...and 345 northings.
    &height, sizeof(double), 1,   //  The height is the constant  23.45 m
    0, 0, 0                       //  and the time is the constant 0.00 s
);
 */
