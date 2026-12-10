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
 LIBS: -lpng
 REQUIRE: drain/{Caster,Castable,FlexibleVariable,Log,RegExp,Sprinter,StringTools,TextStyleVT100,TypeUtils,Variable,VariableBase}.cpp
 REQUIRE: drain/util/{FileInfo,FilePath,FlagBase,Input,JSON,Output,Time,TextReader,ValueScaling}.cpp
 REQUIRE: drain/image/{Geometry,CoordinatePolicy,Image{,File,Frame,Channel,View},FilePng,FilePnm}.cpp

  g ++ -I. -I. drain/examples/Image-example.cpp drain/util/{Caster,Castable,JSON,JSONwriter,RegExp,StringTools,Time,TextReader,ValueScaling,Variable,Log}.cpp drain/image/{Geometry,Coordinates,Image{,Frame,Channel,View},File,FilePng,FilePnm}.cpp -lpng   -o Image-example

  convert -loop 0 -delay 30 pair*-??.png -delay 100 pair*last.png som-anim1.gif

 */
#include <cstring>
#include <iostream>
#include <vector>
#include <list>
#include <limits>
#include <sstream>
//
#include <stdlib.h>
#include <functional>

#include <drain/Log.h>
#include <drain/Variable.h>
#include <drain/util/Point.h>
#include <drain/image/Image.h>
#include <drain/image/ImageTray.h>
#include <drain/image/ImageFile.h>
#include <drain/util/Test.h>

using namespace std;
using namespace drain::image;

template <class T>
std::string str(const T & x){
	std::stringstream sstr;
	sstr << x;
	return sstr.str();
}

/// Checks images: geometry, types, channels, scaling, coordinate policies, copying and overlap of trays.
/**
 *  No files are read or written in the tests.
 */
void run_tests(){

	// Geometry and the default type
	{
		Image image;
		DRAIN_TEST("default: empty", expectTrue, image.isEmpty());

		image.setGeometry(64, 40);
		DRAIN_TEST("geometry: width", expectEqual, image.getWidth(), 64);
		DRAIN_TEST("geometry: height", expectEqual, image.getHeight(), 40);
		DRAIN_TEST("geometry: not empty", expectFalse, image.isEmpty());
		DRAIN_TEST("geometry: one channel", expectEqual, image.getChannelCount(), 1);
		DRAIN_TEST("geometry: one image channel", expectEqual, image.getImageChannelCount(), 1);
		DRAIN_TEST("geometry: no alpha channel", expectEqual, image.getAlphaChannelCount(), 0);
		DRAIN_TEST("default type: unsigned char", expectTrue, image.getType() == typeid(unsigned char));
		DRAIN_TEST("default type: byte size", expectEqual, image.getConf().getEncoding().byteSize, 1);
		DRAIN_TEST("volume", expectEqual, image.getVolume(), 2560);
		DRAIN_TEST("geometry: output", expectEqual, str(image.getGeometry()), "64,40,1,0");
	}

	{
		Image image(640, 480);
		DRAIN_TEST("constructor: width", expectEqual, image.getWidth(), 640);
		DRAIN_TEST("constructor: height", expectEqual, image.getHeight(), 480);
		DRAIN_TEST("constructor: volume", expectEqual, image.getVolume(), 640*480);
	}

	// Several channels: 2 image channels and 1 alpha channel; type and contents
	{
		Image image;
		image.setType<unsigned short>();
		image.setGeometry(3, 2, 2, 1);
		DRAIN_TEST("channels: total", expectEqual, image.getChannelCount(), 3);
		DRAIN_TEST("channels: image", expectEqual, image.getImageChannelCount(), 2);
		DRAIN_TEST("channels: alpha", expectEqual, image.getAlphaChannelCount(), 1);
		DRAIN_TEST("channels: type", expectTrue, image.getType() == typeid(unsigned short));
		DRAIN_TEST("channels: byte size", expectEqual, image.getConf().getEncoding().byteSize, 2);
		DRAIN_TEST("channels: volume (elements)", expectEqual, image.getVolume(), 3*2*3);
		DRAIN_TEST("channels: geometry output", expectEqual, str(image.getGeometry()), "3,2,2,1");
		DRAIN_TEST("channels: area", expectEqual, image.getGeometry().getArea(), 6);

		image.fill(7);
		image.getChannel(1).fill(9);
		DRAIN_TEST("fill: channel 0", expectEqual, image.get<int>(1, 1, 0), 7);
		DRAIN_TEST("fill: channel 1", expectEqual, image.getChannel(1).get<int>(1, 1), 9);
		DRAIN_TEST("fill: channel 0, another pixel", expectEqual, image.getChannel(0).get<int>(2, 1), 7);

		image.getChannel(0).put(2, 1, 1234);
		DRAIN_TEST("put/get: value", expectEqual, image.getChannel(0).get<int>(2, 1), 1234);
		DRAIN_TEST("put/get: other pixel unchanged", expectEqual, image.getChannel(0).get<int>(1, 1), 7);
		DRAIN_TEST("put/get: other channel unchanged", expectEqual, image.getChannel(1).get<int>(2, 1), 9);

		// The copy constructor copies the type and geometry, but not the data
		Image copy(image);
		DRAIN_TEST("copy constructor: width", expectEqual, copy.getWidth(), 3);
		DRAIN_TEST("copy constructor: channels", expectEqual, copy.getChannelCount(), 3);
		DRAIN_TEST("copy constructor: type", expectTrue, copy.getType() == typeid(unsigned short));
		DRAIN_TEST("copy constructor: data is not copied", expectEqual, copy.getChannel(0).get<int>(2, 1), 0);
		DRAIN_TEST("copy constructor: separate buffer", expectTrue, copy.getBuffer() != image.getBuffer());

		// Deep copy copies also the data, but the copy is independent of the original
		Image deep;
		deep.copyDeep(image);
		DRAIN_TEST("copyDeep: value", expectEqual, deep.getChannel(0).get<int>(2, 1), 1234);
		DRAIN_TEST("copyDeep: other channel", expectEqual, deep.getChannel(1).get<int>(0, 0), 9);
		deep.getChannel(0).put(2, 1, 5);
		DRAIN_TEST("copyDeep: independent", expectEqual, image.getChannel(0).get<int>(2, 1), 1234);
	}

	// Name
	{
		Image image(2, 2);
		image.setName("foo");
		DRAIN_TEST("name", expectEqual, image.getName(), "foo");
	}

	// Physical range and scaling of an image and its channels
	{
		Image image(64, 40, 2);
		image.setPhysicalRange(-32.12, +211.21, true);
		DRAIN_TEST("physical range: set", expectTrue, image.getScaling().isPhysical());
		DRAIN_TEST("physical range: output", expectEqual, str(image.getScaling()), "0.954235,-32.12 [-32.12,211.21]");
		DRAIN_TEST("physical range: min", expectEqual, image.getScaling().getMinPhys(), -32.12);
		DRAIN_TEST("physical range: max", expectEqual, image.getScaling().getMaxPhys(), 211.21);

		Channel & red = image.getChannel(0);
		red.setPhysicalRange(-2.0, +2.0, true);
		DRAIN_TEST("channel range: output", expectEqual, str(red.getScaling()), "0.0156863,-2 [-2,2]");
		DRAIN_TEST("channel range: image scaling unchanged", expectEqual, str(image.getScaling()), "0.954235,-32.12 [-32.12,211.21]");

		Channel & channel = image.getChannel(1);
		channel.setPhysicalRange(-1.0, +1.0, true);
		DRAIN_TEST("channel 1 range: min", expectEqual, channel.getScaling().getMinPhys(), -1.0);
		DRAIN_TEST("channel 0 range: independent", expectEqual, red.getScaling().getMinPhys(), -2.0);
	}

	// Coordinate policy
	{
		Image image(64, 40);
		image.setCoordinatePolicy(EdgePolicy::POLAR, EdgePolicy::WRAP, EdgePolicy::LIMIT, EdgePolicy::WRAP);
		DRAIN_TEST("coordinate policy: image", expectEqual, str(image.getCoordinatePolicy()), "POLAR,WRAP,LIMIT,WRAP");

		Channel & channel = image.getChannel(0);
		channel.setCoordinatePolicy(EdgePolicy::LIMIT);
		// REVISED (2026): a single argument fills all the four edges (earlier: only the first one)
		DRAIN_TEST("coordinate policy: channel, one argument", expectEqual, str(channel.getCoordinatePolicy()), "LIMIT");
		DRAIN_TEST("coordinate policy: image unchanged", expectEqual, str(image.getCoordinatePolicy()), "POLAR,WRAP,LIMIT,WRAP");

		channel.setCoordinatePolicy(EdgePolicy::WRAP);
		DRAIN_TEST("coordinate policy: WRAP fills all", expectEqual, str(channel.getCoordinatePolicy()), "WRAP");
		channel.setCoordinatePolicy(EdgePolicy::MIRROR);
		DRAIN_TEST("coordinate policy: MIRROR fills all", expectEqual, str(channel.getCoordinatePolicy()), "MIRROR");

		// POLAR is meaningful only as the x underflow policy, so a single POLAR sets only that.
		channel.setCoordinatePolicy(EdgePolicy::LIMIT);
		channel.setCoordinatePolicy(EdgePolicy::POLAR);
		DRAIN_TEST("coordinate policy: single POLAR sets x underflow only", expectEqual, str(channel.getCoordinatePolicy()), "POLAR,LIMIT,LIMIT,LIMIT");

		channel.setCoordinatePolicy(EdgePolicy::POLAR, EdgePolicy::WRAP, EdgePolicy::LIMIT, EdgePolicy::WRAP);
		DRAIN_TEST("coordinate policy: four arguments", expectEqual, str(channel.getCoordinatePolicy()), "POLAR,WRAP,LIMIT,WRAP");

		CoordinatePolicy policy(EdgePolicy::MIRROR);
		DRAIN_TEST("coordinate policy: constructor fills all", expectEqual, str(policy), "MIRROR");
		channel.setCoordinatePolicy(policy);
		DRAIN_TEST("coordinate policy: from an object", expectEqual, str(channel.getCoordinatePolicy()), "MIRROR");
	}

	// Image trays: overlap of the data buffers
	{
		Image image;
		image.setType<unsigned short>();
		image.setGeometry(3, 2, 2, 1);

		ImageTray<const Channel> channels;
		channels.setChannels(image);
		ImageTray<Image> images;
		images.set(image);

		Image other(640, 480);
		ImageTray<const Channel> otherChannels;
		otherChannels.setChannels(other);

		DRAIN_TEST("tray: channels overlap themselves", expectTrue, channels.hasOverlap(channels));
		DRAIN_TEST("tray: images overlap themselves", expectTrue, images.hasOverlap(images));
		DRAIN_TEST("tray: image overlaps its channels", expectTrue, images.hasOverlap(channels));
		DRAIN_TEST("tray: different images do not overlap", expectFalse, images.hasOverlap(otherChannels));
	}
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	if (argc < 2){
		std::cout << "Image test.";
		std::cout << "Usage:\n";
		std::cout << '\t' << argv[0] << " test\n";
		std::cout << '\t' << argv[0] << " <file> \n";
		std::cout << "Example:\n " << argv[0] << " *.png" << std::endl;
		return 1;
	}


	drain::image::Image input;

	input.setGeometry(64, 40);
	std::cout << input.getConf().getEncoding().byteSize << "byte, vol="<< input.getVolume() << std::endl;
	std::cout << "orig: " << input << std::endl;

	drain::image::ImageFile::read(input, argv[1]);

	input.setName(argv[1]);
	input.setPhysicalRange(-32.12, +211.21, true);
	input.setCoordinatePolicy(EdgePolicy::POLAR, EdgePolicy::WRAP, EdgePolicy::LIMIT, EdgePolicy::WRAP);
	std::cout << "orig: " << input << std::endl;

	Channel & red = input.getChannel(0);
	red.setPhysicalRange(-2.0,+2.0, true);
	std::cout << "red:  " << red << '\n';
	std::cout << '\n';

	/*
	Channel & green = input.getChannel(1);
	green.fill(123);

	Channel & red2 = input.getChannel(0);
	std::cout << "red2: " << red2 << '\n';
	std::cout << '\n';
	 */

	if (input.getChannelCount() > 1){
		Channel & channel = input.getChannel(1);
		//channel.getScaling().setPhysicalRange(-1.0,+1.0);
		channel.setPhysicalRange(-1.0,+1.0, true);
		channel.setCoordinatePolicy(EdgePolicy::LIMIT);
		std::cout << "input channel(1):\n";
		channel.toStream(std::cout);
		std::cout << '\n';
		std::cout << "input channel(1) contents:\n";
		std::cout << channel.getScaling() << '\n';
		std::cout << channel.getCoordinatePolicy() << '\n';
		std::cout << '\n';
		const Channel & channelC = input.getChannel(1);
		std::cout << "const channel(1) contents:\n";
		std::cout << channelC.getScaling() << '\n';
		std::cout << channelC.getCoordinatePolicy() << '\n';
		std::cout << '\n';
		std::cout << "input channel(1) contents:\n";
		std::cout << channel.getScaling() << '\n';
		std::cout << channel.getCoordinatePolicy() << '\n';
		std::cout << '\n';
	}


	std::cout << "image: " << input << '\n';
	std::cout << '\n';

	input.dump(std::cout);
	std::cout << '\n';

	drain::image::ImageFile::write(input, "out.png");

	for (size_t i = 0; i < input.getChannelCount(); ++i) {
		std::stringstream sstr;
		sstr << "out-";
		sstr.width(2);
		sstr.fill('0');
		sstr << i;
		if (i>=input.getImageChannelCount())
			sstr << 'a';
		sstr << ".png";
		std::cout << "writing: " << sstr.str() << '\n';
		drain::image::ImageFile::write(input.getChannel(i), sstr.str());
	}


	ImageTray<const Channel> srcChans;
	srcChans.setChannels(input);
	srcChans.toOStr();
	std::cout << "self-overlap check: " << srcChans.hasOverlap(srcChans) << '\n';

	ImageTray<Image> srcImages;
	srcImages.set(input);
	srcImages.toOStr();

	std::cout << "self-overlap check: " << srcImages.hasOverlap(srcImages) << '\n';

	std::cout << "cross-overlap check: " << srcImages.hasOverlap(srcChans) << '\n';

	ImageTray<const Channel> srcChans2;
	drain::image::Image input2(640, 480);
	srcChans2.setChannels(input2);
	std::cout << "cross-overlap check2: " << srcImages.hasOverlap(srcChans2) << '\n';




	//cerr << "# Sampling vectors image: " << filename << endl;
	// readVectors(input, samples, 500);
	//

	return 0;

}

