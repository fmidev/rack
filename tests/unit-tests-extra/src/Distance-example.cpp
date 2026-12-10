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

int main(int argc, char **argv){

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
