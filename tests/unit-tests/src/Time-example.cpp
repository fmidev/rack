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
  REQUIRE: drain/util/{Log,TextStyleVT100,Time}.cpp
 */

#include <cstring>
#include <stdlib.h>
#include <iostream>

#include <drain/Log.h>
#include <drain/util/Time.h>
#include <drain/util/Point.h>
#include <drain/util/Test.h>

/// Checks parsing and formatting of time (in GMT)
/**
 *  NOTE: a new Time object is initialized with the current time (see Time::reset), and the fields missing
 *  from the input format (like seconds in "%Y%m%d%H%M") keep their current values. Hence, the test formats
 *  below always contain all the fields needed, including seconds.
 */
void run_tests(){

	// Unix seconds of 2018-11-16 22:58:00 UTC: 1542409080
	{
		drain::Time time("20181116225800", "%Y%m%d%H%M%S");
		DRAIN_TEST("parse: unix seconds", expectEqual, time.getTime(), 1542409080);
		DRAIN_TEST("parse: year", expectEqual, time.getTm().tm_year, 118);
		DRAIN_TEST("parse: month (from 0)", expectEqual, time.getTm().tm_mon, 10);
		DRAIN_TEST("parse: day", expectEqual, time.getTm().tm_mday, 16);
		DRAIN_TEST("parse: hour", expectEqual, time.getTm().tm_hour, 22);
		DRAIN_TEST("parse: minute", expectEqual, time.getTm().tm_min, 58);
		DRAIN_TEST("format: default", expectEqual, time.str("%Y%m%d%H%M"), "201811162258");
		DRAIN_TEST("format: ISO date", expectEqual, time.str("%Y-%m-%d"), "2018-11-16");
		DRAIN_TEST("format: Finnish", expectEqual, time.str("%d.%m.%Y %H:%M,%S"), "16.11.2018 22:58,00");
	}

	// Other input formats
	{
		drain::Time time("2018/11/16 22:58:00", "%Y/%m/%d %H:%M:%S");
		DRAIN_TEST("parse: slashes", expectEqual, time.getTime(), 1542409080);
	}

	// Unix seconds
	{
		drain::Time time(1542409080);
		DRAIN_TEST("unix seconds: formatted", expectEqual, time.str("%Y-%m-%d %H:%M:%S"), "2018-11-16 22:58:00");
		drain::Time epoch(0);
		DRAIN_TEST("unix seconds: epoch", expectEqual, epoch.str("%Y%m%d%H%M%S"), "19700101000000");
	}

	// Updating, several subsequent calls
	{
		drain::Time time("20181116225800", "%Y%m%d%H%M%S");
		time.setTime(1542409080 + 3600);
		DRAIN_TEST("update: one hour later", expectEqual, time.str("%Y%m%d%H%M"), "201811162358");
		time.setTime(1542409080 + 2*3600);
		DRAIN_TEST("update: over midnight", expectEqual, time.str("%Y%m%d%H%M"), "201811170058");
	}

	// Leap day
	{
		drain::Time time("20240229000000", "%Y%m%d%H%M%S");
		DRAIN_TEST("leap day: parsed", expectEqual, time.str("%Y-%m-%d"), "2024-02-29");
		time.setTime(time.getTime() + 24*3600);
		DRAIN_TEST("leap day: next day", expectEqual, time.str("%Y-%m-%d"), "2024-03-01");
	}

	// Invalid input
	{
		bool thrown = false;
		try {
			drain::Time time("not a time", "%Y%m%d%H%M%S");
		}
		catch (const std::exception & e){
			thrown = true;
		}
		DRAIN_TEST("invalid input: exception (strict mode)", expectTrue, thrown);
	}
}

/// Demonstrates usage of drain::Time class.
/**

 Oddities with time zone. Looks like it is GMT initially, but changes to local(e) (e.g. EET)
 if unix seconds are given (%s):

 \code
   ./Time-example '0 2018/11/16 22:58' '%s %Y/%m/%d %H:%M' '%d.%m.%Y %H:%M,%S %Z'
   ./Time-example '2018/11/16 22:58'   '%Y/%m/%d %H:%M'    '%d.%m.%Y %H:%M,%S %Z'
   ./Time-example '2018/11/16 22:58 0' '%Y/%m/%d %H:%M %s' '%d.%m.%Y %H:%M,%S %Z'
   \endcode
*/
int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	/// Initialize with current time.
	drain::Time time;

	// Set input formatting.
	std::string formatIn("%Y%m%d%H%M");

	// Set output formatting.
	std::string formatOut("%d.%m.%Y %H:%M,%S");

	switch (argc){
	case 4:
		formatOut = argv[3];
		// no break
	case 3:
		formatIn = argv[2];
		// no break
	case 2:
		time.setTime(argv[1], formatIn);
		break;
	default:
		std::cout << "Formats given string. Use quotes if the strings contain spaces.\n";
		std::cout << "Usage:\n  "   << argv[0] << " test\n";
		std::cout << "Usage:\n  "   << argv[0] << " <time-string> [<format-in>]  [<format-out>]\n";
		std::cout << "Example:\n  " << argv[0] << " '" << time.str(formatIn) << "' '" << formatIn << "' '" << formatOut << "'" << std::endl;
	}

	std::cout << "default:   " << time.str() << std::endl;
	std::cout << "formatted: " << time.str(formatOut) << std::endl;

	return 0;
}
