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
 pikamake.sh drain/examples/Unituple-example.cpp

 REQUIRE: drain/{Caster,Castable,Log,RegExp,Sprinter,StringTools,TextStyleVT100,TypeUtils,Variable,VariableBase}.cpp
 REQUIRE: drain/image/Geometry.cpp


 // drain/util/{Caster,Castable,JSONwriter,LinearScale,Log,RegExp,StringTools,Variable}.cpp
g ++ -I. drain/examples/Castable-example.cpp drain/util/{Caster,Castable,JSONwriter,RegExp,StringTools,Variable}.cpp -o Castable-example
 */

#include <vector>
#include <set>
#include <list>
#include <iterator>
#include <algorithm>
#include <numeric>

#include <assert.h>

#include <drain/UniTuple.h>
#include <drain/util/Frame.h>
#include <drain/util/Range.h>
#include <drain/util/Point.h>
#include <drain/util/Rectangle.h>
#include <drain/util/ValueScaling.h>
#include <drain/image/Geometry.h>

// template <class T, size_t N>
// void test(const std::string & title, drain::UniTuple<T,N> & tuple);


template <class TU>
void test(TU & tuple, const std::string & title="");



int main(int argc, char **argv){

	//Test<3> test;
	//test.set("reijo", 47, "ei", true);


	if (argc <= 1){
		std::cout << "Demonstrates storing values to Castables and Referencers.\n";
		std::cout << "Usage:\n   " << argv[0] << " <input1> <input2> ... ]\n";
		std::cout << "Example:\n " << argv[0] << " 123.45  456.789E+6 Åland ... ]\n\n";
	}


	drain::image::AreaGeometry area(480, 360);
	std::cout << "Area " << area << '=' << area.getArea() << '\n';
	test(area);

	drain::image::Geometry geometry({640,400,3,1});
	std::cout << "Geom " << geometry << ", area=" << geometry.area << '\n';
	test(geometry);

	//geometry = {1024, 800};
	geometry = {800, 600, 3, 1}; // RGBA
	geometry.set({1024, 800}); // channels still: 3,1
	//geometry.assign({1024, 800});
	std::cout << "Geom " << geometry << ", area=" << geometry.area << '\n';
	//geometry = v;
	geometry.setArea(area.tuple());
	std::cout << "Geom " << geometry << ", area=" << geometry.area << '\n';
	// geometry = area;
	std::cout << "Geom " << geometry << ", area=" << geometry.area << '\n';
	// drain::image::Geometry g2({1024, 800});

	//return 1;
	drain::Frame2D<double> kehys(123.2,456.2);
	//test(typeid(typeof(kehys)).name(), kehys);
	test(kehys);
	//drain::Frame2D <int> kehys(123,456);
	//return 1;

	drain::Range<double> reijo(123.4, 567.89);
	reijo.set(122.28819,21.2217);
	test(reijo);




	// TODO: consider rename Vector2D, 3D, 4D (x,y,z,t)?
	drain::Point2D<int> location(120, 340);
	location.set(123, 4567);
	test(location);

	drain::Point3D<double> fly(320.2, 240.8, 50.2);
	fly.set(123.4, 282.2, 91.2);
	test(fly);

	drain::Rectangle<double> finland(2.0, 6.0, 3.0, 7.0);
	// std::cout << " Bbox init: " << finland << std::endl;
	finland.set(20.0, 60.0, 30.0, 70.0);
	test(finland, "Finland");

	drain::Point2D<double> lowerLeft(finland, 0);
	drain::Point2D<double> upperRight(finland, 2);
	// test("Piggyback point", locationRef);
	std::cout << " Bbox special:" << lowerLeft << '|' << upperRight << std::endl;
	test(upperRight, "Referenced: upperLeft (of BBOX)");

	finland.fill(123.345);
	finland.lowerLeft.fill(5);
	finland.lowerLeft = 3.1;
	drain::Rectangle<double> sweden(finland);
	finland.set(20.0, 60.0, 30.0, 70.0);
	test(sweden, "But what about Sweden?");


	drain::ValueScaling skaala(0.5, -32);
	//std::cout << skaala.fwd(85) << std::endl;
	//std::cout << skaala.inv(+5.0) << std::endl;
	//std::cout << skaala.tuple() << std::endl;
	//skaala.set(1111);
	//skaala.set(0,0,0,0);
	std::cout << skaala.tuple() << std::endl;

	skaala.set(1);	            std::cout << skaala.tuple() << std::endl;
	skaala.set(1,2);	        std::cout << skaala.tuple() << std::endl;
	//skaala.set(1.0, 2.0, 3.0);	std::cout << skaala.tuple() << std::endl;
	//skaala.set(1,2L,3,(char)4);	std::cout << skaala.tuple() << std::endl;

	test(skaala, "Scaling");

	for (int i=1; i<argc; ++i){

		const char *s = argv[i];
		std::cout << "Arg " << i << ":\t" << s << '\n';

		std::string str = s;
		// UNUSED: int k = atoi(s);
		// UNUSED: double d = atof(s);

	}

	// std::cout << "---------\n\n";
	// std::cout << "Storage type: pair<int,int>\n";
	// std::pair<int,int> range(12,34);
	// std::cout << cr << '\n';

	return 0;
}



//template <class T, size_t N>
//void test(const std::string & title, drain::UniTuple<T,N> & tuple){

template <class TU>
void test(TU & tuple, const std::string & title){

	typedef typename TU::tuple_t tuple_t;

	std::cout << "\n\n------------------\n";
	//std::cout << title << ": "<< tuple_t::tuple_size << " elements of type " << typeid(typename tuple_t::value_type).name() << "\n\n";
	std::cout << drain::TypeName<TU>::str(); // << "\n\n";
	if (!title.empty()){
		std::cout << " – " << title;
	}
	std::cout << "\n\n";

	std::cout << "Test: output.\n";
	std::cout << tuple << '\n';
	std::cout << std::endl;

	std::cout << "Test: copy const, assignment etc..\n";
	// Same class
	TU same1(tuple);
	assert(same1 == tuple);
	TU same2 = tuple;
	assert(same2 == tuple);
	TU same3;
	same3 = tuple;
	assert(same3 == tuple);
	// Basic tuple
	tuple_t similar1(tuple);
	assert(similar1 == tuple);
	tuple_t similar2 = tuple;
	assert(similar2 == tuple);
	tuple_t similar3;
	similar3 = tuple;
	assert(similar3 == tuple);


	std::cout << tuple << '\n';
	std::cout << std::endl;


	std::cout << "Test: iteration.\n";
	typename tuple_t::iterator it = tuple.begin();
	typename tuple_t::const_iterator cit = tuple.begin();
	for (size_t i = 0; i < tuple.size(); ++i) {
		std::cout << i << '\t' << tuple[i] << '\t' << *cit << '\t' << *it << '\n';
		assert(*it  == tuple[i]);
		assert(*cit == tuple[i]);
		//if (*cit != tuple[i]){std::cerr << "Error" << "\n";}
		++cit;
		++it;
	}
	std::cout << '\n';
	std::cout << std::endl;

	std::cout << "Test: copy values to std Sequences.\n";
	std::cout << tuple << " -> \n";
	std::vector<typename tuple_t::value_type> v;
	tuple.toSequence(v);
	std::copy(v.begin(), v.end(), std::ostream_iterator<double>(std::cout, ","));
	std::cout << "# vector\n";
	std::list<typename tuple_t::value_type> l;
	tuple.toSequence(l);
	std::copy(l.begin(), l.end(), std::ostream_iterator<double>(std::cout, ","));
	std::cout << "# list\n";
	std::set<typename tuple_t::value_type> s;
	tuple.toSequence(s);
	std::copy(s.begin(), s.end(), std::ostream_iterator<double>(std::cout, ","));
	std::cout << "# set\n";
	//std::cout << "\n";
	std::cout << std::endl;


	std::cout << "Test: assign a double vector of same size.\n"; // What about ints..
	std::vector<double> v2(tuple.size());
	std::iota(v2.begin(), v2.end(), 1);
	//std::generate(v2.begin(), v2.end(), rand);
	std::cout << "vector: ";
	std::copy(v2.begin(), v2.end(), std::ostream_iterator<double>(std::cout, ","));
	std::cout << " -> \n tuple: ";
	tuple.assignSequence(v2);
	std::cout << tuple << '\n';
	std::vector<double> v3;
	tuple.toSequence(v3);
	assert(v3 == v2);
	std::cout << " ----- \n\n";


}

