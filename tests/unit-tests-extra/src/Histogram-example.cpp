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


int main(int argc, char **argv){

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

