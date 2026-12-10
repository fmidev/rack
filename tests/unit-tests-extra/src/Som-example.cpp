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
 REQUIRE: drain/image/{Geometry,CoordinatePolicy,Image{File,Frame,,Channel,View},File{Png,Pnm}}.cpp
 LIBS: -lpng

 g ++ -I. drain/examples/Som-example.cpp drain/util/{Caster,Castable,JSON,JSONwriter,StringTools,RegExp,Time,TextReader,ValueScaling,ValueReader,Variable,Log}.cpp drain/image/{Geometry,Coordinates,Image{Frame,,Channel,View},File{Png,Pnm}}.cpp  -lpng   -o Som-example

  convert -loop 0 -delay 30 som-??.png -delay 100 som-last.png som-anim1.gif
  for i in som-??.png som-last.png; do convert +append $i rgb.png pair-$i; done
  convert -loop 0 -delay 30 pair-*.png -delay 100 som-last.png som-anim1.gif

  for i in som-*.png; do echo $i; convert +append $i rgb.png pair-$i; done
  for i in som-*.png; do echo $i; convert -frame 1 +append $i rgb.png pair-$i; done
  convert -loop 0 -delay 30 pair*-??.png -delay 100 pair*last.png som-anim1.gif

 */
#include <iostream>
#include <vector>
#include <list>
#include <limits>
#include <sstream>

//
#include <stdlib.h>
//#include <cmath>
#include <drain/Log.h>
#include <drain/Variable.h>
#include <drain/image/Image.h>
#include <drain/image/ImageFile.h>
#include <drain/image/FilePng.h>

#include <drain/util/Point.h>
#include <drain/util/Som.h>
#include <drain/util/SomUtils.h> // somToImage()



using namespace std;
using namespace drain;

typedef vector<double> vectorD;
typedef list<vectorD> vectorData;

/// Simple iterable (*it)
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


ostream & operator<<(ostream & ostr, const vectorD & v){
	return toOStream(ostr, v, ',');
};

ostream & operator<<(ostream & ostr, const vectorData & d){
	return toOStream(ostr, d, '\n');
};



void readVectors(int argc, char **argv, vectorData & data){

	Variable variable(typeid(double));
	vectorD v;

	for (int l = 1; l < argc; ++l) {
		variable = (const char *)argv[l];
		// variable.info();
		cerr << l << '\t' << variable << '\n';
		variable.toSequence(v);
		data.push_back(v);
	}

	//cerr << "Read input vectors, N=" << argc << endl;

}

//void readVectors(const drain::image::Image & input, vectorData & samples, int count = 0){
void readVectors(drain::image::Image & input, vectorData & samples, int count = 0){

	if (count > 0)
		samples.resize(count);

	//vectorD empty(*samples.begin());
	vectorD empty(input.getImageChannelCount(), 0.0); // 255.0);

	std::cerr << " size" << empty.size() << endl;

	drain::Point2D<int> p;

	const int width  = input.getWidth();
	const int height = input.getHeight();

	for (vectorData::iterator it = samples.begin(); it != samples.end(); ++it) {
		it->resize(3);
		p.setLocation(random()%width, random()%height);
		input.getPixel<double>(p, *it);
		input.putPixel<double>(p, empty);
		//input.putPixel<double>(p, 0);
	}

}

int main(int argc, char **argv){

	if (argc < 2){
		cout << "Self-Organizing Map demonstration for 3d vector samples." << endl;
		cout << "Creates a SOM with random 3d vectors and ";
		cout << "stores the map as an RGB image 'som-00.png'.\n";
		cout << "Then, trains the map with the given samples, ";
		cout << "storing the map as as 'som-<i>.png'.";
		cout << "Usage:\n";
		cout << '\t' << argv[0] << " <file> [coeff0] [rounds] [verbosity]\n";
		cout << "\t# " << argv[0] << " <x1>,<y1>,<z1>  <x1>,<y1>,<z1> <x1>,<y1>,<z1> \n";
		cout << "Example: ";
		cout << '\t' << argv[0] << " ./rgb.png \n";
		cout << "Example: " << argv[0] << " 255,12,3 13,243,15 121,22,244" << endl;
		return 1;
	}

	Logger mout(__FILE__);
	getLog().setVerbosity(5);

	Som<vectorD> som(10,12);

	som.fill(vectorD(3));
	// cout << som << endl;
	// float sample[] = {1.0f, 1.0f, 1.0f};


	vectorData samples;

	size_t somImageWidth  = 320;
	size_t somImageHeight = 200;
	double coeff = 0.9;
	int rounds = 20;

	const string filename(argv[1]);
	if (drain::image::FilePng::fileInfo.checkPath(filename)){
		//if (filename.find(".png") != string::npos){
		// Assume image file
		mout.note("# Reading image: ", filename);
		drain::image::Image input;
		drain::image::ImageFile::read(input, filename);
		//somImageWidth  = input.getWidth();
		//somImageHeight = input.getHeight();
		mout.info("# Sampling vectors image: ", filename);
		//readVectors(input, samples, 500);std::max(som.getWidth(), som.getHeight())
		readVectors(input, samples, 2*std::max(input.getWidth(), input.getHeight()));

		drain::image::ImageFile::write(input, "som-samples.png");

		switch (argc){
		case 5:
			getLog().setVerbosity(argv[4]);
			// getLog().setVerbosity(atoi(argv[4]));
			// no break
		case 4:
			rounds = atoi(argv[3]);
			// no break
		case 3:
			coeff = atof(argv[2]);
			break;
		case 1:
			break;
		default:
			cerr << "# (extra parameters?) " << coeff << endl;
		}
		//
	}
	else {
		// Read program arguments directly as sample vectors
		cerr << "# Initializing with vectors:\n";
		readVectors(argc, argv, samples);
		cerr << "N=" << samples.size() << '\n';
	}

	som.initialise(uniformRandomVector256<double>); // consider Som<double>
	// mout.info(sprinter(som));

	/// Set neighborhoodFunction
	som.setDistanceFunction( euclideanDistance2 );  // utils
	som.setMixingFunction( vectorMix ); // utils

	double radius =  std::max(som.getWidth(), som.getHeight());


	drain::image::Image image;
	somToImage(som, image, somImageWidth, somImageHeight); // SomUtils
	drain::image::ImageFile::write(image, "som-00.png");

	int i,j;

	for (int k = 1; k < rounds; ++k) {

		mout.note("Round", k, "\t radius:", radius, "\t coeff:", coeff);
		// mout.info() << "Neighbourhood radius:" << radius << mout.endl;
		// mout.info() << "Learning coefficient:" << coeff  << mout.endl;

		som.setNeighbourhoodRadius( radius );
		som.setLearningCoefficient( coeff );

		int count = 0;
		mout.debug(" found: ");
		for (vectorData::const_iterator it = samples.begin(); it != samples.end(); ++it) {
			som.findBestMatchingUnit(*it, i, j);
			mout.debug(sprinter(*it), "\t => ", i, ',', j);
			som.train(*it, i, j);
			if (count > 20){
				mout.debug() << "... " << mout.endl;
				count = 0;
			}
			else
				++count;
		}		

		/// Save current map
		somToImage(som, image, somImageWidth, somImageHeight);
		stringstream str;
		str << "som-";
		str.width(2);
		str.fill('0');
		str << k;
		if (k == (rounds-1))
			str << "last";
		str << ".png";
		drain::image::ImageFile::write(image, str.str());
		mout.info("wrote ", str.str());

		radius = radius*0.5  + 0.1;
		coeff  = coeff*0.79  + 0.2;

	}

	return 0;

}

