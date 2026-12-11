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
   REQUIRE: drain/util/{Caster,Castable,Log,StringTools,Sprinter,Reference,RegExp,TextStyleVT100,TypeUtils}.cpp
   REQUIRE: drain/util/BeanLike.cpp
   REQUIRE: drain/image/DistanceModel{,Linear,Exponential}.cpp
 */

#include <stdlib.h>
#include <iostream>
#include <list>
#include <drain/util/Point.h>
//#include <drain/image/CoordinateHandler.h> // Coordinate(Overflow)Policy
#include <drain/image/DistanceModelLinear.h>
#include <drain/image/DistanceModelExponential.h>
#include <drain/util/Test.h>
#include <cmath>
#include <cstring>

/*
void demo(drain::image::DistanceModel & model){

	drain::image::DistanceNeighbourhood nb;

	for (const auto & e: drain::Enum<drain::image::DistanceModel::PIXEL_ADJACENCY>::dict){

		std::cout << e.first << " (" << e.second << ")" << std::endl;
		//model.setRadius(radius);
		model.createChain(nb, (drain::image::DistanceModel::PIXEL_ADJACENCY) e.second); // cast compulsory!
		//model.createChain(nb, e.second);
		std::cout << nb << std::endl;

	}

}
*/

template <class M>
void demo2(const M & model){ // , drain::image::DistanceModel::topol_t t

	std::cout << drain::TypeName<M>::str() << "(" << model.getRadiusHorz() << ',' << model.getRadiusVert() << ")"  << '\n';
	// << " topology:" << t << ")"

	drain::image::DistanceNeighbourhood nb;
	model.createChain(nb, true); // , t);
	std::cout << nb << '\n';
	//std::cout << '\n';

};

template <class M>
drain::image::DistanceNeighbourhood chain(M & model, const std::string & topology){
	model.setTopology(topology);
	drain::image::DistanceNeighbourhood nb;
	model.createChain(nb, true);
	return nb;
}

bool near(float a, float b, float tolerance = 1e-4){
	return std::fabs(a - b) <= tolerance;
}

/// Distance models: neighbourhood chains of 4, 8 and 16-connected topologies.
void run_tests(){

	drain::image::DistanceModelLinear model;
	model.setMax(255);
	model.setRadius(3.0);

	drain::image::DistanceModelExponential modelExp;
	modelExp.setMax(255);
	modelExp.setRadius(3.0);

	DRAIN_TEST("radius (horizontal, forward)", expectEqual, model.getRadiusHorz().forward, 3.0f);
	DRAIN_TEST("radius (vertical, backward)", expectEqual, model.getRadiusVert().backward, 3.0f);

	// Linear: coefficient = max / radius * distance, here 255/3 = 85 for a unit step
	{
		drain::image::DistanceNeighbourhood nb = chain(model, "4-CONNECTED");
		DRAIN_TEST("linear 4-conn: elements (half of the neighbours)", expectEqual, nb.size(), 2);
		DRAIN_TEST("linear 4-conn: step (-1,0)", expectEqual, drain::sprinter(nb[0].diff).str(), "-1,0");
		DRAIN_TEST("linear 4-conn: coeff", expectTrue, near(nb[0].coeff, 85.0f));
	}
	{
		drain::image::DistanceNeighbourhood nb = chain(model, "8-CONNECTED");
		DRAIN_TEST("linear 8-conn: elements", expectEqual, nb.size(), 4);
		DRAIN_TEST("linear 8-conn: diagonal coeff", expectTrue, near(nb[0].coeff, 85.0f*std::sqrt(2.0f), 1e-3f));
		DRAIN_TEST("linear 8-conn: straight coeff", expectTrue, near(nb[2].coeff, 85.0f));
	}
	{
		drain::image::DistanceNeighbourhood nb = chain(model, "16-CONNECTED");
		DRAIN_TEST("linear 16-conn: elements", expectEqual, nb.size(), 8);
		DRAIN_TEST("linear 16-conn: knight move (-1,-2) coeff", expectTrue, near(nb[0].coeff, 190.066f, 1e-2f));
	}

	// Exponential: coefficient = 2^(-2*distance/radius), that is, the half-life is half of the radius,
	// by design: to match the half-width of the linear model (see DistanceModelExponential).
	{
		drain::image::DistanceNeighbourhood nb = chain(modelExp, "4-CONNECTED");
		DRAIN_TEST("exponential 4-conn: elements", expectEqual, nb.size(), 2);
		DRAIN_TEST("exponential 4-conn: coeff", expectTrue, near(nb[0].coeff, std::pow(2.0f, -2.0f/3.0f), 1e-4f));
	}
	{
		drain::image::DistanceNeighbourhood nb = chain(modelExp, "8-CONNECTED");
		DRAIN_TEST("exponential 8-conn: elements", expectEqual, nb.size(), 4);
		DRAIN_TEST("exponential 8-conn: diagonal coeff", expectTrue, near(nb[0].coeff, 0.520219f));
	}
	{
		drain::image::DistanceNeighbourhood nb = chain(modelExp, "16-CONNECTED");
		DRAIN_TEST("exponential 16-conn: elements", expectEqual, nb.size(), 8);
		DRAIN_TEST("exponential 16-conn: knight move coeff", expectTrue, near(nb[0].coeff, 0.355837f));
	}

	// Printed form
	{
		drain::image::DistanceNeighbourhood nb = chain(model, "4-CONNECTED");
		std::stringstream sstr;
		for (const auto & e: nb){
			sstr << e << ';';
		}
		DRAIN_TEST("printed chain", expectEqual, sstr.str(), "-1,+0: 85;+0,-1: 85;");
	}

	// NOTE: topology CONN_UNSET gives a warning ("illegal topology value") and an empty chain.
	{
		drain::image::DistanceNeighbourhood nb = chain(model, "CONN_UNSET");
		DRAIN_TEST("unset topology: empty chain", expectEqual, nb.size(), 0);
	}
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	float radius = 10.0;

	std::string topology;

	// drain::image::DistanceModel::dist_t;
	// int topology = 16;
	// std::string topology = "16-CONNECTED";

	switch (argc){
	case 3:
		topology = argv[2];
		// no break
	case 2:
		radius = atof(argv[1]);
		break;
	default:
		std::cerr << "Demonstrates distances.\n";
		//std::cerr << "Usage:\n\t"   << argv[0] << " <radius> [<topology>]  # Topology = 4-CONNECTED, 8-CONNECTED or 16-CONNECTED \n";
		std::cerr << "Usage:\n\t"   << argv[0] << " <radius> [<topology>]\n";
		std::cerr << "Examples:\n\t";
		// std::cerr << argv[0] << " 9 8-CONNECTED  # Topology = 4-CONNECTED, 8-CONNECTED or 16-CONNECTED \n";
		std::cerr << argv[0] << " 9 \n";
		exit(-1);
	}

	typedef drain::Enum<drain::image::DistanceModel::PIXEL_ADJACENCY> enum_dict_t;
	enum_dict_t::dict_t::keylist_t l;

	if (!topology.empty()){
		l.push_back(topology);
	}
	else {
		enum_dict_t::dict.getKeys(l);
	}


	drain::image::DistanceModelLinear model;
	model.setMax(255);
	model.setRadius(radius);

	drain::image::DistanceModelExponential modelExp;
	modelExp.setMax(255);
	modelExp.setRadius(radius);

	//typedef drain::image::DistanceModel::topol_t topol_t;
	for (const std::string & key: l){

		// topol_t t = (topol_t)drain::image::DistanceModel::PixelAdjacencyFlagger::getValueNEW(key);

		//std::cout << e.first << " (" << e.second << ")" << std::endl;
		std::cout << key << "\n\n"; // << " (#" << t

		model.setTopology(key);
		demo2(model);

		modelExp.setTopology(key);
		demo2(modelExp);
		std::cout << '\n';
	}


	// Basically Enum<value_t>::dict;
	// model.setTopology(drain::Enum<drain::image::DistanceModel::PIXEL_ADJACENCY>::dict.getValue(topology));
	// model.setTopology(drain::image::DistanceModel::PixelAdjacencyFlagger::getValueNEW(topology));


}
