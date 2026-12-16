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
REQUIRE:    drain/{Log,TextStyleVT100}.cpp

 Tests of the test macros of drain/util/Test.h themselves.
 */

#include <cstring>
#include <iostream>
#include <map>
#include <stdexcept>
#include <vector>

#include <drain/Log.h>
#include <drain/util/Test.h>

void run_tests(){

	drain::Log::USE_VT100 = false;

	std::vector<int> v = {1, 2, 3};

	// Code that throws
	DRAIN_TEST_EXCEPTION("throw statement", throw std::runtime_error("boom"));
	DRAIN_TEST_EXCEPTION("std::vector::at() out of range", v.at(10));
	// The code may contain commas
	DRAIN_TEST_EXCEPTION("commas in the code", std::map<int,int>().at(1), std::map<int,int>().at(2));
	// Several statements
	DRAIN_TEST_EXCEPTION("several statements", int i = 0; v.at(i); v.at(i + 100));
	// Errors of the Logger are exceptions
	DRAIN_TEST_EXCEPTION("Logger error", drain::Logger mout("File.cpp", "func"); mout.error("expected error"));

	// Code that does not throw
	DRAIN_TEST_NO_EXCEPTION("valid index", v.at(1));
	DRAIN_TEST_NO_EXCEPTION("empty code block", {});

	// The test itself fails (throws) if the expectation is not met: check it
	{
		bool failed = false;
		try {
			DRAIN_TEST_EXCEPTION("must fail: no exception raised", v.at(0));
		}
		catch (const std::exception &){
			failed = true;
		}
		DRAIN_TEST("DRAIN_TEST_EXCEPTION fails if nothing is thrown", expectTrue, failed);
	}
	{
		bool failed = false;
		try {
			DRAIN_TEST_NO_EXCEPTION("must fail: exception raised", v.at(10));
		}
		catch (const std::exception &){
			failed = true;
		}
		DRAIN_TEST("DRAIN_TEST_NO_EXCEPTION fails if something is thrown", expectTrue, failed);
	}
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	std::cerr << "Tests the test macros DRAIN_TEST_EXCEPTION and DRAIN_TEST_NO_EXCEPTION.\n";
	std::cerr << "Usage:\n\t" << argv[0] << " test\n";
	return 1;
}
