#ifndef RACK_UNIT_TEST_DATA_H
#define RACK_UNIT_TEST_DATA_H

#include <cstdlib>
#include <string>

/// Path of a file in the shared test data directory, tests/data/static (also used by cli-tests).
/**
 *  The directory is given in environment variable TEST_DATA, set by "make tests".
 *  If unset, the programs are assumed to be run in directory out/ of a unit test directory.
 */
inline
std::string getTestDataFile(const std::string & filename){
	const char *dir = std::getenv("TEST_DATA");
	return std::string(dir ? dir : "../../data/static") + '/' + filename;
}

#endif
