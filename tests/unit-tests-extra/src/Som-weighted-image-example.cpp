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
 REQUIRE: drain/{Caster,Castable,FlexibleVariable,Log,Reference,RegExp,Sprinter,StringTools,TextStyleVT100,TypeUtils,Variable,VariableBase}.cpp
 REQUIRE: drain/util/{FileInfo,FilePath,FlagBase,Input,JSON,Output,TextReader,Time,ValueScaling}.cpp
     was: drain/util/{Caster,Castable,Input,JSON,FileInfo,FilePath,Flags,Output,RegExp,Sprinter,StringTools,TextReader,Time,ValueScaling,Variable,Log}.cpp
 REQUIRE: drain/image/{Geometry,CoordinatePolicy,Image,ImageChannel,ImageFrame,ImageFile,File{Png,Pnm}}.cpp
 too much: drain/image/{Geometry,CoordinatePolicy,Image*,File{Png,Pnm}}.cpp
 LIBS:    -lpng

 g + + -I. drain/examples/Som-weighted-image-example.cpp drain/util/{Caster,Castable,JSON,JSONwriter,RegExp,StringTools,Time,TextReader,ValueReader,ValueScaling,Variable,Log}.cpp drain/image/{Geometry,Coordinates,Image*,File{Png,Pnm}}.cpp  -lpng   -o Som-weighted-image-example
 */
#include <iostream>
#include <vector>
#include <list>
#include <limits>
#include <sstream>

//
#include <stdlib.h>
#include <math.h>
//#include <cmath>
#include <drain/Variable.h>
#include <drain/util/Point.h>
#include <drain/util/Som.h>
#include <drain/util/SomUtils.h>
#include <drain/util/WeightedVector.h>
#include <drain/image/Image.h>
#include <drain/image/ImageFile.h>


using namespace std;
using namespace drain;

typedef WeightedVector<double> vectorW;
typedef std::list<vectorW> vectorData;

template <class T>
ostream & toOStream(ostream & ostr, const T & v, char separator){
	char c = 0;
	for (typename T::const_iterator it = v.begin(); it != v.end(); ++it){
		if (c)
			ostr << c;
		ostr << *it;
		c = separator;
	}
	return ostr;
};


/*
ostream & operator<<(ostream & ostr, const vectorW & v){
	return toOStream(ostr, v, ',');
};
*/

ostream & operator<<(ostream & ostr, const vectorData & d){
	return toOStream(ostr, d, '\n');
};


namespace drain {

template <>
Som<vectorW>::Som(int width, int height){
	setGeometry(width, height);
	//setDistanceFunction( euclideanDistance2 );    // consider Som<double>
	//setMixingFunction( vectorMix ); // consider Som<double>
	setDistanceFunction( vectorW::defaultDistance2 );
	setMixingFunction( vectorW::euclideanMixingFunction );

}

/*
  template <>
  void Som<vectorW>::fill(const vectorW  & sample){

  }
 **/


static
void randomWeightedVector(vectorW & x) {

	for (int k = 0; k < x.size(); ++k){
		x[k] = static_cast<double>(rand() & 0xff);
		x.weight[k] = 0.75;
	}
	//x[k] = static_cast<T2>(rand() & 0xffff)/static_cast<T2>(0xf00);
	//x[2] = 101;
}


}



/*
void readVectors(int argc, char **argv, vectorData & data){
  Variable variable;
  variable.setType(typeid(double));
  static vectorD v;

  for (int l = 1; l < argc; ++l) {
    variable = (const char *)argv[l];
    // variable.info();
    cerr << variable << '\n';
    variable.toVector(v);
    data.push_back(v);
  }

  cerr << "Read input vectors, N=" << argc << endl;

}
 */

void getWeight(int i, int j, double alpha, double beta, double gamma, vector<double> & weight){

	weight[0] = 0.5 + 0.5*cos(static_cast<double>(i)   * alpha);
	weight[1] = 0.5 + 0.5*cos(static_cast<double>(j)   *  beta);
	weight[2] = 0.5 + 0.5*cos(static_cast<double>(i+j) * gamma);
	/*
  switch (k){
  case 0:
    return cos(static_cast<double>(i)*alpha);
  case 1:
    return cos(static_cast<double>(j)*beta);
  case 2: 
    return cos(static_cast<double>(i+j)*gamma);
  default:
    // throw...
    return 0.0;
  }
	 */
	//return 1.0;
}

void readVectors(const drain::image::Image & input, vectorData & samples, int count = 0){

	if (count > 0)
		samples.resize(count);

	drain::Point2D<int> p;

	const int width  = input.getWidth();
	const int height = input.getHeight();

	const double alpha =  9.0* M_PI / static_cast<double>(width);
	const double  beta = 11.0* M_PI / static_cast<double>(height);
	const double gamma = 13.0* M_PI / static_cast<double>(height+width);

	int i;
	int j;
	for (vectorData::iterator it = samples.begin(); it != samples.end(); ++it) {
		it->resize(3);
		i = random()%width;
		j = random()%height;
		p.setLocation(random()%width, random()%height);
		input.getPixel<double>(p, *it);
		getWeight(i,j, alpha, beta, gamma, it->weight);
	}

}


int main(int argc, char **argv){

	if (argc < 2){
		cout << "Self-Organizing Map demonstration for 3d vector samples." << endl;
		cout << "Creates a SOM with random 3d vectors and" << endl;
		cout << "stores the map as an RGB image 'som-00.png'." << endl;
		cout << "Then, trains the map with the given samples," << endl;
		cout << "storing the map as as 'som-<i>.png'." << endl;
		cout << "Usage:\n\t" << argv[0] << " <x1>,<y1>,<z1>  <x1>,<y1>,<z1>  <x1>,<y1>,<z1> " << endl;
		cout << "Example:\n\t" << argv[0] << " 255,12,3 13,243,15 121,22,244" << endl;
		return 0;
	}


	Som<vectorW> som(5,7);

	som.fill(vectorW(3));
	cout << som << endl;
	//float sample[] = {1.0f, 1.0f, 1.0f};

	som.initialise(randomWeightedVector); // consider Som<double>
	cout << som << endl;

	cout << "Initialized" << endl;

	vectorData samples;

	const string filename(argv[1]);
	if (filename.find(".png") != string::npos){
		// Assume image file
		drain::image::Image input;
		drain::image::ImageFile::read(input, filename);
		readVectors(input, samples, 200);
		cout << samples << '\n';
	}
	else {
		cout << "vector read not implemented " << endl;
		// Read program arguments directly sample vectors
		// readVectors(argc, argv, samples);
	}

	/*
	vectorData::iterator it  = samples.begin();
	vectorData::iterator it2 = it;
	it2++;
	vectorData::iterator it3 = it2;
	it3++;

	cout << "eka  " << *it  << '\n';
	cout << "toka " << *it2 << '\n';
	vectorW::euclideanMixingFunction(*it, *it2, 0.5, *it3);
	cout << "tulos" << *it3 << '\n';
	exit(-1);
	*/
	/// Set neighborhoodFunction
	// som.setDistanceFunction( WeightedVector<double>::defaultDistance2 );   
	// som.setMixingFunction( WeightedVector<double>::euclideanMixingFunction ); 

	double radius =  std::max(som.getWidth(), som.getHeight());
	double coeff = 0.9;

	drain::image::Image image;
	somToImage(som, image, 320, 200);
	drain::image::ImageFile::write(image, "som-00.png");

	int i,j;
	for (int k = 1; k < 10; ++k) {

		cout << "Neighbourhood radius:" << radius << endl;
		cout << "Learning coefficient:" << coeff  << endl;

		som.setNeighbourhoodRadius( radius );
		som.setLearningCoefficient( coeff );

		for (vectorData::const_iterator it = samples.begin(); it != samples.end(); ++it) {
			som.findBestMatchingUnit(*it, i, j);
			cerr << "found: " << i << ',' << j << endl;
			som.train(*it, i, j);
		}

		somToImage(som, image, 320, 200);
		stringstream str;
		str << "som-";
		str.width(2);
		str.fill('0');
		str << k << ".png";
		drain::image::ImageFile::write(image, str.str());

		radius *= 0.8;
		coeff  *= 0.95;

	}

	return 0;

}

