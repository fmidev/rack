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
 *

RE: drain/util/{Log,Sprinter,String}.cpp data/{EncodingODIM,ODIMPath}.cpp

REQUIRE: src/data/{EncodingODIM,ODIMPath,Quantity}.cpp
FLAGS: -I../src -I/usr/include/hdf5/serial
LIBS: -L../../drain/Debug/  -ldrain

g + + -I.. -L../drain/Debug/ examples/Hi5Read-example.cpp hi5/Hi5.cpp hi5/Hi5Read.cpp  -ldrain -lhdf5 -o Hi5Read-example
 */

#include <cmath>
#include <cstring>
#include <iostream>
#include <sstream>

#include <drain/Log.h>
#include <drain/util/Test.h>

#include "data/Quantity.h"
#include "data/QuantityMap.h"

using namespace rack;

template <class T>
std::string str(const T & x){
	std::stringstream sstr;
	sstr << x;
	return sstr.str();
}

/// True, if the values are equal within a tolerance.
static
bool close(double x, double y, double tolerance = 1e-4){
	return std::fabs(x - y) < tolerance;
}

/// Checks value scaling, ODIM encoding and quantity definitions
void run_tests(){

	// Value scaling: physical = scale * storage + offset
	{
		drain::ValueScaling scaling = {0.5, -32, {-32.0, +80.0}};
		DRAIN_TEST("scaling: scale", expectEqual, scaling.scale, 0.5);
		DRAIN_TEST("scaling: offset", expectEqual, scaling.offset, -32.0);
		DRAIN_TEST("scaling: physical range", expectEqual, str(scaling.physRange), "-32,80");
		DRAIN_TEST("scaling: min", expectEqual, scaling.getMinPhys(), -32.0);
		DRAIN_TEST("scaling: max", expectEqual, scaling.getMaxPhys(), 80.0);
		DRAIN_TEST("scaling: is physical", expectTrue, scaling.isPhysical());
		DRAIN_TEST("scaling: fwd", expectEqual, scaling.fwd(100), 18.0);
		DRAIN_TEST("scaling: inv", expectEqual, scaling.inv(18), 100.0);
		DRAIN_TEST("scaling: output", expectEqual, str(scaling), "0.5,-32 [-32,80]");

		drain::ValueScaling copy;
		copy = scaling;
		DRAIN_TEST("scaling: copy", expectEqual, str(copy), str(scaling));

		drain::ValueScaling unit;
		DRAIN_TEST("scaling: default scale", expectEqual, unit.scale, 1.0);
		DRAIN_TEST("scaling: default offset", expectEqual, unit.offset, 0.0);
		DRAIN_TEST("scaling: default is not physical", expectFalse, unit.isPhysical());
		DRAIN_TEST("scaling: default, identity", expectEqual, unit.fwd(7), 7.0);

		// Reference map: the tuple elements can be accessed through keys
		drain::ReferenceMap rmap;
		rmap.link("sc", scaling.tuple(), "m/s");
		DRAIN_TEST("scaling: linked to reference map", expectEqual, rmap["sc"].toStr(), "0.5,-32");
	}

	// ODIM encoding
	{
		EncodingODIM odim = {'C', +0.5, -32.0, 0.0, 255.0, {-32.0, 80.0}};
		DRAIN_TEST("encoding: type", expectEqual, odim.type, "C");
		DRAIN_TEST("encoding: gain", expectEqual, odim.scaling.scale, 0.5);
		DRAIN_TEST("encoding: offset", expectEqual, odim.scaling.offset, -32.0);
		DRAIN_TEST("encoding: nodata", expectEqual, odim.nodata, 0.0);
		DRAIN_TEST("encoding: undetect", expectEqual, odim.undetect, 255.0);
		DRAIN_TEST("encoding: physical range", expectEqual, str(odim.scaling.physRange), "-32,80");
		DRAIN_TEST("encoding: is set", expectTrue, odim.isSet());
		DRAIN_TEST("encoding: default is not set", expectFalse, EncodingODIM().isSet());
		DRAIN_TEST("encoding: output", expectEqual, str(odim),
				"{what:type:\"C\",what:gain:0.5,what:offset:-32,what:undetect:255,what:nodata:0}");

		EncodingODIM copy;
		copy = odim;
		DRAIN_TEST("encoding: assignment, type", expectEqual, copy.type, "C");
		DRAIN_TEST("encoding: assignment, gain", expectEqual, copy.scaling.scale, 0.5);
		DRAIN_TEST("encoding: similar after copy", expectTrue, EncodingODIM::haveSimilarEncoding(copy, odim));
		copy.scaling.scale = 1.0;
		DRAIN_TEST("encoding: not similar after change", expectFalse, EncodingODIM::haveSimilarEncoding(copy, odim));
		DRAIN_TEST("encoding: original unchanged", expectEqual, odim.scaling.scale, 0.5);

		// Gain and offset derived from a physical range
		EncodingODIM ranged = {'S', {-32.0, 80.0}};
		DRAIN_TEST("range: type", expectEqual, ranged.type, "S");
		DRAIN_TEST("range: nodata", expectEqual, ranged.nodata, 65535.0);
		DRAIN_TEST("range: undetect", expectEqual, ranged.undetect, 0.0);
		DRAIN_TEST("range: min value near the lowest code", expectTrue, close(ranged.scaling.fwd(1.0), -32.0, 0.01));
		DRAIN_TEST("range: max value near the highest code", expectTrue, close(ranged.scaling.fwd(65534.0), 80.0, 0.01));

		EncodingODIM typed;
		typed.setTypeDefaults(typeid(unsigned char));
		DRAIN_TEST("type defaults: type", expectEqual, typed.type, "C");
		DRAIN_TEST("type defaults: undetect", expectEqual, typed.undetect, 0.0);
		DRAIN_TEST("type defaults: nodata", expectEqual, typed.nodata, 255.0);
		DRAIN_TEST("type defaults: gain", expectEqual, typed.scaling.scale, 1.0);
		typed.setScaling(0.5, -32);
		DRAIN_TEST("setScaling: gain", expectEqual, typed.scaling.scale, 0.5);
		DRAIN_TEST("setScaling: offset", expectEqual, typed.scaling.offset, -32.0);
		typed.setRange(-10, 20);
		DRAIN_TEST("setRange: range", expectEqual, str(typed.scaling.physRange), "-10,20");
		DRAIN_TEST("setRange: lowest code", expectTrue, close(typed.scaling.fwd(1.0), -10.0, 0.01));
		DRAIN_TEST("setRange: highest code", expectTrue, close(typed.scaling.fwd(254.0), 20.0, 0.01));
	}

	// Quantity
	{
		Quantity quantity("DBZH", QuantitySelector("DBZH"), {-32.0, 64.0}, 'C',
				{
						{'C', +0.5, -32.0,   0.0, 255.0, {-32.0, 80.0}},
						{'S', {-32.0, 80.0}}
				},
				-33.0);

		DRAIN_TEST("quantity: name", expectEqual, quantity.name, "DBZH");
		DRAIN_TEST("quantity: default type", expectEqual, quantity.defaultType, 'C');
		DRAIN_TEST("quantity: physical range", expectEqual, str(quantity.physicalRange), "-32,64");
		DRAIN_TEST("quantity: has undetect value", expectTrue, quantity.hasUndetectValue());
		DRAIN_TEST("quantity: undetect value", expectEqual, quantity.undetectValue, -33.0);
		DRAIN_TEST("quantity: number of encodings", expectEqual, quantity.size(), 2);
		DRAIN_TEST("quantity: default encoding", expectEqual, quantity.get().type, "C");
		DRAIN_TEST("quantity: encoding by type char", expectEqual, quantity.get('S').type, "S");
		DRAIN_TEST("quantity: encoding by type string", expectEqual, quantity.get("C").scaling.scale, 0.5);
		DRAIN_TEST("quantity: applicable key", expectTrue, quantity.isApplicable("DBZH"));
		DRAIN_TEST("quantity: not applicable key", expectFalse, quantity.isApplicable("TH"));

		quantity.unsetZero();
		DRAIN_TEST("quantity: unsetZero", expectFalse, quantity.hasUndetectValue());
		quantity.setZero(-30.0);
		DRAIN_TEST("quantity: setZero", expectEqual, quantity.undetectValue, -30.0);

		Quantity copy(quantity);
		DRAIN_TEST("quantity: copy, name", expectEqual, copy.name, "DBZH");
		DRAIN_TEST("quantity: copy, encodings", expectEqual, copy.size(), 2);
	}

	// Default quantities
	{
		QuantityMap & qmap = getQuantityMap();
		DRAIN_TEST("quantity map: main key", expectTrue, qmap.hasKey("DBZ"));
		DRAIN_TEST("quantity map: variant is not a key", expectFalse, qmap.hasKey("DBZH"));
		DRAIN_TEST("quantity map: variant is a quantity", expectTrue, qmap.hasQuantity("DBZH"));
		DRAIN_TEST("quantity map: another variant", expectTrue, qmap.hasQuantity("TH"));
		DRAIN_TEST("quantity map: unknown", expectFalse, qmap.hasQuantity("FOOBAR"));
		DRAIN_TEST("quantity map: variant resolved to main quantity", expectEqual, qmap.get("DBZH").name, qmap.DBZ.name);
		DRAIN_TEST("quantity map: DBZ default type", expectEqual, qmap.DBZ.defaultType, 'C');
		DRAIN_TEST("quantity map: DBZ range", expectEqual, str(qmap.get("DBZH").physicalRange), "-32,60");
		DRAIN_TEST("quantity map: QIND range", expectEqual, str(qmap.QIND.physicalRange), "0,1");

		EncodingODIM odim;
		DRAIN_TEST("quantity defaults: known", expectTrue, qmap.setQuantityDefaults(odim, "DBZH"));
		DRAIN_TEST("quantity defaults: type", expectEqual, odim.type, "C");
		DRAIN_TEST("quantity defaults: gain", expectEqual, odim.scaling.scale, 0.5);
		DRAIN_TEST("quantity defaults: offset", expectEqual, odim.scaling.offset, -32.0);

		EncodingODIM odim2;
		DRAIN_TEST("quantity defaults: type override", expectTrue, qmap.setQuantityDefaults(odim2, "VRAD", "type=S"));
		DRAIN_TEST("quantity defaults: overridden type", expectEqual, odim2.type, "S");

		EncodingODIM odim3;
		DRAIN_TEST("quantity defaults: unknown quantity", expectFalse, qmap.setQuantityDefaults(odim3, "UNKNOWN_Q"));
	}
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	std::cout << "Value scaling, ODIM encoding and quantity definitions\n";
	std::cout << "Usage:   " << argv[0] << " test\n";
	std::cout << "         " << argv[0] << " [<quantity> ...]\n\n";

	QuantityMap & qmap = getQuantityMap();
	for (int i = 1; i < argc; ++i){
		EncodingODIM odim;
		const bool ok = qmap.setQuantityDefaults(odim, argv[i]);
		std::cout << argv[i] << ": " << (ok ? "" : "(unknown) ") << odim << '\n';
	}

	return 0;
}
