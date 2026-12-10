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
  pikamake.sh drain/examples/Log-example.cpp

  REQUIRE: drain/util/{Log,TextStyleVT100}.cpp

 */
#include <iostream>
#include <fstream>
#include <list>
#include <string.h>

#include <drain/Log.h>


void fnc1(drain::Log & log, int n = 1000){

	drain::Logger mout(log, __FILE__, __FUNCTION__);

	mout.startTiming(n, " samples...");

	const int max = n*1000;
	mout.note() << "counting to: " <<  max;

	for (int i = 0; i < max; ++i) {
		std::cout << "Counting: " << i << '\r' << std::flush;
	}
	std::cout << std::endl;

	mout << "finished";

}



int main(int argc, const char **argv){

	//drain::getLog().setVerbosity(5);


	drain::TextStyleVT100 vt100;

	vt100.set(drain::TextStyle::BLUE, drain::TextStyle::UNDERLINE);

	std::stringstream sstr;
	vt100.write(sstr, drain::TextStyle::BLUE, "Kokeilu", " jatkuu..", drain::TextStyle::RED, "...valkoisena",
			drain::TextStyle::BOLD, " kuuna ",
			drain::TextStyle::UNDERLINE, drain::TextStyle::DIM, "haaleana", drain::TextStyle::REVERSE, " reverssinä ",
			drain::TextStyle::BOLD, " polttosena ", drain::TextStyle::GREEN);

	std::cout << sstr.str() << std::endl;

	const drain::Notification notif(__FUNCTION__, drain::TextStyle::GREEN, drain::TextStyle::UNDERLINE);

	std::cout << notif.vt100color << "TEST"  << std::endl;


	std::ofstream ofstr;
	int level = LOG_NOTICE;

	switch (argc) {
		case 3:
			ofstr.open(argv[2], std::ios::out);
			// no break
		case 2:
			level = atoi(argv[1]);
			break;
		default:
			std::cerr << "Logger demo\n";
			std::cerr << "Usage:   " << argv[0] << " <level> [<filename>]\n";
			std::cerr << "Example: " << argv[0] << " " << level << "\n";
			std::cerr << "Example: " << argv[0] << " " << level << " out.log \n";
			std::cerr << std::endl;
			//return;
	}

	std::ostream & ostr = ofstr.is_open() ? ofstr : std::cerr;

	//drain::Log log(ostr, level);
	drain::Log log(std::cerr, level);

	drain::Logger::TIMING = true;

	drain::Logger mout(log, __FILE__, __FUNCTION__);

	mout.startTiming(__FUNCTION__);

	/*
	mout.warn("Weijo");
	mout.warn("test") << "mäki");
	mout.special("Keijo" << mout;
	*/

	for (const auto & entry: drain::Log::statusDict){
		std::cout << entry.first << '=' << entry.second << '\n';
	}

	//mout.note(log.getDict);mout;
	/*
	//const drain::Log::notif_dict_t & dict = drain::Log::statusDict; //log.getDict();
	const drain::Log::status_dict_t & dict = drain::Log::statusDict; //log.getDict();
	for (size_t i=0; i<dict.size(); ++i){
		//std::cout << notif.key << '\n';
		const drain::Notification & notif = dict[i];
		if (!notif.key.empty())
			std::cout << i << '=' << notif.key << '\n';
	}
	*/

	//std::list<std::ostream *> outs = {&std::cout, &std::cerr};
	//std::ofstream ofstr();

	try {
		mout.warn("Direct warning!");
		mout.note("Nyt nextille (", level, ") levelille");
		fnc1(log, 10);
		fnc1(log, 100);
		mout.debug3("Deeply uninteresting");
		mout.debug2("More hairy details");
		mout.debug("Buggy jump");
		mout.info("For interested reader.");
		//mout.ok("Done.");
		mout.ok("Jumping to 'ostr'...");
		log.setOstr(ostr);
		mout.note("Check this out");
		mout.special("Starting parallel processing");
		mout.experimental("Trial and error...");
		mout.unimplemented("Future extension!");
		mout.success("Wow! Check this out");
		mout.obsolete("But you still use this?");
		mout.warn("Mind the gap!");
		mout.attention("Attention, please...!");
		mout.deprecating("This will removed");
		//mout.error("Now something really wrong");
		mout.error("Mäki");
		mout.critical("Mindblowing fatal failure");
	} catch (const std::exception & e) {
		std::cerr << "Yes, I caught the exception: " << e.what() << std::endl;
		std::cerr << "\033[0m"; // TODO drain::TextStyleVT100;ostr ;
	}

}
