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
	REQUIRE: drain/{Caster,Castable,FlexibleVariable,Log,RegExp,Reference,Sprinter,StringTools,TypeUtils,TextStyleVT100,Variable,VariableBase}.cpp
	REQUIRE: drain/util/{Histogram,FlagBase,FileInfo,FilePath,Input,JSON,Output,Time,TextReader,ValueScaling}.cpp
	REQUIRE: drain/image/{CoordinatePolicy,Geometry,Image{File,Frame,,Channel},FilePng,FilePnm}.cpp
	LIBS:    -lpng
 */
#include <iostream>
#include <vector>
#include <list>
#include <limits>
#include <sstream>

//
#include <stdlib.h>

#include <drain/Log.h>

#include <drain/util/Histogram.h>
#include <drain/image/Image.h>
#include <drain/image/ImageFile.h>
#include <drain/util/Test.h>
#include <cstring>


/*
template <class>
void gnuplotDumpSelected(const drain::Histogram &h, container){
	const drain::Histogram::vect_t & v = h.getVector();
}
*/

inline
void gnuplotDump(const drain::Histogram &h, std::ostream & ostr = std::cout){

	const drain::Histogram::vect_t & v = h.getVector();

	ostr << "# [0," << h.getSize() << "[";
	if (h.scaling.isPhysical())
		ostr << " -> [" << h.scaling.physRange << "[";
	ostr << '\n';

	//for (drain::Histogram::vect_t::const_iterator it=v.begin(); it=v.end(); ++it){
	for (std::size_t i=0; i<v.size(); ++i){
		if (v[i] > 0)
			ostr << i << '\t' << h.scaling.fwd(i) << '\t' << v[i] << '\n';
	}

}


/// Histogram of a few values: bins, statistics, scaling.
void run_tests(){

	drain::Histogram h(10);
	DRAIN_TEST("size", expectEqual, h.getSize(), 10);
	DRAIN_TEST("empty: sample count", expectEqual, h.getSampleCount(), 0);

	h.setRange(0.0, 10.0);
	// Each bin i covers [i, i+1[
	for (double x: {1.0, 1.5, 2.2, 3.7, 3.9, 9.5}){
		h.increment(x);
	}
	DRAIN_TEST("bins: bin 1 (two values)", expectEqual, h.getVector()[1], 2);
	DRAIN_TEST("bins: bin 2", expectEqual, h.getVector()[2], 1);
	DRAIN_TEST("bins: bin 3", expectEqual, h.getVector()[3], 2);
	DRAIN_TEST("bins: bin 9", expectEqual, h.getVector()[9], 1);
	DRAIN_TEST("bins: empty bin", expectEqual, h.getVector()[5], 0);

	h.clearBins();
	DRAIN_TEST("clearBins: bin 1", expectEqual, h.getVector()[1], 0);
	DRAIN_TEST("clearBins: size unchanged", expectEqual, h.getSize(), 10);

	// compute() of a container
	std::vector<double> data = {1.0, 1.0, 2.0, 5.0, 5.0, 5.0};
	h.setRange(0.0, 10.0);
	h.compute(data);
	DRAIN_TEST("compute: sample count", expectEqual, h.getSampleCount(), 6);
	DRAIN_TEST("compute: bin 1", expectEqual, h.getVector()[1], 2);
	DRAIN_TEST("compute: bin 5", expectEqual, h.getVector()[5], 3);
	DRAIN_TEST("compute: min", expectEqual, h.getMin<double>(), 1.0);
	DRAIN_TEST("compute: max", expectEqual, h.getMax<double>(), 5.0);
	DRAIN_TEST("compute: sum", expectEqual, h.getSum<double>(), 1.0*2 + 2.0 + 5.0*3);
	DRAIN_TEST("compute: mean", expectEqual, h.getMean<double>(), 19.0/6.0);

	// Recommended sizes
	DRAIN_TEST("recommended size: unsigned char", expectEqual, drain::Histogram::recommendSizeByType(typeid(unsigned char)), 256);
	DRAIN_TEST("autoSize: unchanged if already set", expectEqual, h.autoSize(typeid(unsigned char)), 10);
	drain::Histogram h0(0);
	DRAIN_TEST("autoSize: set by type", expectEqual, h0.autoSize(typeid(unsigned char)), 256);

	// Image: values 0..255 once each
	drain::image::Image img;
	img.setType<unsigned char>();
	img.setGeometry(16, 16);
	{
		unsigned int i = 0;
		for (auto & elem: img){
			elem = (i++) & 0xff;
		}
	}
	drain::Histogram hi(256);
	hi.compute(img, img.getType());
	DRAIN_TEST("image: sample count", expectEqual, hi.getSampleCount(), 256);
	DRAIN_TEST("image: each bin has one", expectEqual, hi.getVector()[200], 1);
	DRAIN_TEST("image: min", expectEqual, hi.getMin<int>(), 0);
	DRAIN_TEST("image: max", expectEqual, hi.getMax<int>(), 255);
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	drain::Logger mout(__FILE__);
	drain::getLog().setVerbosity(8);

	drain::image::Image img;

	drain::Histogram histogram(256);

	drain::Range<double> physicalRange(0.0, 0.0);

	//drain::ValueScaling scaling;
	switch (argc) {
	case 5:
		histogram.setRange(atof(argv[3]), atof(argv[4]));
		// physicalRange.set(atof(argv[3]), atof(argv[4]));
		/* no break */
	case 3:
		histogram.setSize(atoi(argv[2]));
		/* no break */
	case 2:
		mout.note("Reading image: ", argv[1]);
		drain::image::ImageFile::read(img, argv[1]);
		break;
	default:
		std::cout << "Demonstrates computing histogram of a given image file.";
		std::cout << "Usage:\n";
		std::cout << '\t' << argv[0] << " <file.png>  \n";
		std::cout << '\t' << argv[0] << " <file.png> [bins] [physMin physMax]\n";
		std::cout << "Example: " << argv[0] << " image.png" << std::endl;
		return 1;
		break;
  }

  const std::type_info & type = img.getType();

  mout.note("Histogram size: ", histogram.autoSize(type), " bins");


  const drain::ValueScaling & scaling = img.getScaling();
  if (scaling.isScaled()){
	  histogram.deriveScaling(scaling, type);
	  mout.note("Derived physical range [", histogram.scaling.getPhysicalRange(), "[ from image: ", img);
  }
  else {
	  if (physicalRange.empty()){
		  mout.note("Range ", physicalRange);
	  }
	  mout.advice("Input image has no scaling, consider supplying range parameter corresponding to [0", drain::Type::call<drain::typeMax, double>(type), ']');
  }


  /*
  if (!histogram.scaling.isPhysical()){ // == if set above, case args==5
	  // Never is!? (In freshly read images)
	  histogram.deriveScaling(scaling, type);
  }
  */

  // histogram.setRange(img.getScaling().getPhysicalRange());
  // histogram.setRange();
  // histogram.setScale(img.getScaling());
  // histogram.setScale(drain::Type::call<drain::typeMin, double>(t), drain::Type::call<drain::typeMax, double>(t));
  //histogram.setScale(0, 255);
  histogram.compute(img, type);

  gnuplotDump(histogram);

  /*
  for (char c: "asmdvXN") {
	  std::cout << '\t' << c << '=' <<  histogram.getValue(c) << '\n';
  }
  */
  std::cerr << "samples=" << histogram.getSampleCount() << '\n';

  std::cerr << "sumScaled=" << histogram.getSum<double>() << '\n';


  // std::cout << histogram << std::endl;


  //drain::image::File::read(input2, argv[2]);
  

  return 0;

}

