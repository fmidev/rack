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
#include <drain/util/Test.h>
#include <sstream>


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



/// Messages written to a stringstream: filtering by verbosity, the format, exceptions.
void run_tests(){

	// The expected texts are plain: no colours, even if the log is a terminal (see drain/util/Test.h, TestLogStyle).
	drain::Log::USE_VT100 = false;

	{
		std::stringstream sstr;
		drain::Log log(sstr, LOG_NOTICE);
		DRAIN_TEST("verbosity", expectEqual, log.getVerbosity(), LOG_NOTICE);
		{
			drain::Logger mout(log, "File.cpp", "func");
			mout.warn("Direct warning ", 5);
			mout.note("note ", 1);
			mout.info("hidden info");
			mout.debug("hidden debug");
			mout.ok("hidden ok");
			mout.success("hidden success");
			mout.special("special");
			mout.attention("att");
		}
		// NOTE: the prefix "File:func:" appears only if the level of the message is more severe than the verbosity
		// (not for the messages of the very level of verbosity: note, special)
		DRAIN_TEST("verbosity NOTICE: filtering and format", expectEqual, sstr.str(),
				"[    warn] File:func: Direct warning 5\n"
				"[    note] note 1\n"
				"[ special] special\n"
				"[attention] File:func: att\n");

		log.setVerbosity(LOG_ERR);
		sstr.str("");
		{
			drain::Logger mout(log, "File.cpp", "func");
			mout.warn("hidden");
		}
		DRAIN_TEST("verbosity ERR: warnings hidden", expectEqual, sstr.str(), "");
	}

	{
		std::stringstream sstr;
		drain::Log log(sstr, LOG_DEBUG);
		{
			drain::Logger mout(log, "File.cpp", "func");
			mout.ok("ok");
			mout.info("info");
			mout.debug("dbg");
			mout.debug2("hidden dbg2");
			mout.reject("rej");
			mout.accept("acc");
			mout.pending("pend");
			mout.fail("fail");
			mout.advice("adv");
			mout.revised("rev");
			mout.experimental("exp");
			mout.deprecating("dep");
		}
		DRAIN_TEST("verbosity DEBUG: all up to debug", expectEqual, sstr.str(),
				"[      ok] File:func: ok\n"
				"[    info] File:func: info\n"
				"[   debug] dbg\n"
				"[  reject] File:func: rej\n"
				"[  accept] File:func: acc\n"
				"[ pending] File:func: pend\n"
				"[    fail] File:func: fail\n"
				"[  advice] File:func: adv\n"
				"[ revised] File:func: rev\n"
				"[experimental] File:func: exp\n"
				"[deprecating] File:func: dep\n");

		// Stream style: ends with mout.endl. REVISED: without it the message is no more lost silently, but reported
		// as INCOMPLETE (when the next message starts, or the Logger is destroyed), with the prefix of the Logger.
		sstr.str("");
		{
			drain::Logger mout(log, "File.cpp", "func");
			mout.note() << "lost" << 3;
			mout.warn() << "w" << 1 << mout.endl;
		}
		DRAIN_TEST("stream style: unflushed message reported", expectEqual, sstr.str(),
				"[INCOMPLETE] Unflushed message of [File:func], level NOTE (missing 'mout.endl'?): lost3\n"
				"[    warn] File:func: w1\n");
		sstr.str("");
		{
			drain::Logger mout(log, "File.cpp", "func");
			mout.info() << "dropped"; // below verbosity: still reported, because it is a bug in the code
		}
		DRAIN_TEST("stream style: unflushed message reported at destruction", expectEqual, sstr.str(),
				"[INCOMPLETE] Unflushed message of [File:func], level INFO (missing 'mout.endl'?): dropped\n");
	}

	// Errors throw an exception (if verbosity is above LOG_ERR); REVISED: the message no more ends with a VT100 reset
	{
		std::stringstream sstr;
		drain::Log log(sstr, LOG_NOTICE);
		std::string what;
		try {
			drain::Logger mout(log, "File.cpp", "func");
			mout.error("boom");
		}
		catch (const std::exception & e){
			what = e.what();
		}
		DRAIN_TEST("error: exception raised", expectEqual, what, "File:func: boom");

		// Same with the exception macros; the Logger stays usable after the exception
		DRAIN_TEST_EXCEPTION("error: exception", drain::Logger mout(log, "File.cpp", "func"); mout.error("boom"));
		DRAIN_TEST_EXCEPTION("critical: exception", drain::Logger mout(log, "File.cpp", "func"); mout.critical("fatal"));
		DRAIN_TEST_NO_EXCEPTION("warn: no exception", drain::Logger mout(log, "File.cpp", "func"); mout.warn("just a warning"));
		// Errors throw only if the verbosity is above LOG_ERR: the level of the message is then not an "exception" but a message
		log.setVerbosity(LOG_ERR);
		DRAIN_TEST_NO_EXCEPTION("error at verbosity ERR: no exception", drain::Logger mout(log, "File.cpp", "func"); mout.error("quiet"));
	}

	// Status dictionary
	DRAIN_TEST("statusDict: error", expectEqual, drain::Log::statusDict.at(LOG_ERR), "ERROR");
	DRAIN_TEST("statusDict: warning", expectEqual, drain::Log::statusDict.at(LOG_WARNING), "WARNING");
	DRAIN_TEST("statusDict: note", expectEqual, drain::Log::statusDict.at(LOG_NOTICE), "NOTE");
	DRAIN_TEST("statusDict: info", expectEqual, drain::Log::statusDict.at(LOG_INFO), "INFO");
	DRAIN_TEST("statusDict: debug", expectEqual, drain::Log::statusDict.at(LOG_DEBUG), "DEBUG");
	// REVISED: the key of level 0 was misspelled "EMERGENGY"
	DRAIN_TEST("statusDict: emergency", expectEqual, drain::Log::statusDict.at(LOG_EMERG), "EMERGENCY");
}

int main(int argc, const char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO); // the global log, used by the test macros; the checks use their own Log objects
		run_tests();
		return 0;
	}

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
		mout.error("Mäki"); // throws: the rest of this block is skipped
	} catch (const std::exception & e) {
		std::cerr << "Yes, I caught the exception: " << e.what() << std::endl;
		std::cerr << "\033[0m"; // TODO drain::TextStyleVT100;ostr ;
	}

	// An error throws an exception, so the lines after it were never reached. Hence a block of its own for critical().
	try {
		mout.critical("Mindblowing fatal failure");
	} catch (const std::exception & e) {
		std::cerr << "Yes, I caught the exception: " << e.what() << std::endl;
		std::cerr << "\033[0m"; // TODO drain::TextStyleVT100;ostr ;
	}

}
