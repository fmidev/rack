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

  REQUIRE: drain/{RegExp,Sprinter}.cpp

 */
#include <cstring>
#include <iostream>
#include <list>
#include <stdexcept>
#include <drain/RegExp.h>
#include <drain/util/Test.h>


using namespace std;
using namespace drain;

void run_tests(){

	// Construction and state
	{
		RegExp r;
		DRAIN_TEST("Default: empty", expectTrue, r.empty());
		DRAIN_TEST("Default: not set", expectFalse, r.isSet());

		r.setExpression("[[:digit:]]+");
		DRAIN_TEST("Set: is set", expectTrue, r.isSet());
		DRAIN_CHECK(expectEqual, r.toStr(), "[[:digit:]]+");

		r.reset();
		DRAIN_TEST("Reset: empty again", expectTrue, r.empty());
	}

	// Invalid expression: throws, and leaves the object empty
	{
		RegExp r("a+");
		bool thrown = false;
		try {
			r.setExpression("(unclosed");
		}
		catch (const std::runtime_error & e) {
			thrown = true;
		}
		DRAIN_TEST("Syntax error: exception", expectTrue, thrown);
		DRAIN_TEST("Syntax error: expression cleared", expectTrue, r.empty());
	}

	// Testing (accept / reject)
	{
		RegExp numberCheck("[[:digit:]]");
		DRAIN_TEST("Contains digits", expectTrue, numberCheck.test("abc123"));
		DRAIN_TEST("Contains no digits", expectFalse, numberCheck.test("abc"));

		RegExp nonAlnumCheck("[^[:alnum:]]");
		DRAIN_TEST("Contains non-alphanumeric", expectTrue, nonAlnumCheck.test("TAV-378"));
		DRAIN_TEST("Contains only alphanumeric", expectFalse, nonAlnumCheck.test("TAV378"));

		RegExp anchored("^[0-9]+$");
		DRAIN_TEST("Anchored: whole string", expectTrue, anchored.test("2024"));
		DRAIN_TEST("Anchored: trailing garbage", expectFalse, anchored.test("2024x"));
	}

	// Matching with sub-expressions: result[0] is the whole match, result[i] the i-th group
	{
		RegExp r("([[:alpha:]]{1,3})-([[:digit:]]{1,3})$");

		DRAIN_TEST("Execute: match code", expectEqual, r.execute("TAV-378"), 0);
		DRAIN_TEST("Execute: result count", expectEqual, r.result.size(), 3);
		DRAIN_CHECK(expectEqual, r.result[0], "TAV-378");
		DRAIN_CHECK(expectEqual, r.result[1], "TAV");
		DRAIN_CHECK(expectEqual, r.result[2], "378");

		DRAIN_TEST("Execute: no match code", expectEqual, r.execute("TAV"), REG_NOMATCH);
		DRAIN_TEST("Execute: no match, empty result", expectTrue, r.result.empty());
	}

	// Dataset path, as in the usage examples. The leading greedy ".*" takes as much as it can,
	// so the groups catch the last two path elements only.
	{
		RegExp r(".*(data|dataset)([0-9]+)/(data|quality)([0-9]+)/?$");
		DRAIN_TEST("Path: match code", expectEqual, r.execute("/dataset1/data4/quality2"), 0);
		DRAIN_CHECK(expectEqual, r.result.size(), 5);
		DRAIN_CHECK(expectEqual, r.result[1], "data");
		DRAIN_CHECK(expectEqual, r.result[2], "4");
		DRAIN_CHECK(expectEqual, r.result[3], "quality");
		DRAIN_CHECK(expectEqual, r.result[4], "2");

		DRAIN_TEST("Path: not a dataset path", expectEqual, r.execute("/dataset1/where"), REG_NOMATCH);
	}

	// Matching into an external STL sequence
	{
		RegExp r("([a-z]+)=([0-9]+)");
		std::list<std::string> matches;
		DRAIN_TEST("External result: match code", expectEqual, r.execute("size=42", matches), 0);
		DRAIN_CHECK(expectEqual, matches.size(), 3);
		DRAIN_CHECK(expectEqual, matches.back(), "42");
	}

	// Replacing (all non-overlapping matches)
	{
		std::string result;

		RegExp digits("[[:digit:]]");
		digits.replace("a1b22", "*", result);
		DRAIN_TEST("Replace digits", expectEqual, result, "a*b**");

		digits.replace("abc", "*", result);
		DRAIN_TEST("Replace: no match leaves string intact", expectEqual, result, "abc");

		RegExp word("[[:alpha:]]+");
		word.replace("foo 12 bar", "X", result);
		DRAIN_TEST("Replace words", expectEqual, result, "X 12 X");
	}

	// Flags
	{
		RegExp caseSensitive("abc");
		DRAIN_TEST("Case sensitive by default", expectFalse, caseSensitive.test("ABC"));

		RegExp caseInsensitive("abc", REG_EXTENDED | REG_ICASE);
		DRAIN_TEST("Constructor flags: stored", expectEqual, caseInsensitive.flags, REG_EXTENDED | REG_ICASE);
		DRAIN_TEST("Constructor flags: case insensitive", expectTrue, caseInsensitive.test("ABC"));

		RegExp viaSetter;
		viaSetter.setExpression("abc", REG_EXTENDED | REG_ICASE);
		DRAIN_TEST("setExpression flags: case insensitive", expectTrue, viaSetter.test("ABC"));

		// Flags survive copying and assignment
		RegExp copy(caseInsensitive);
		DRAIN_TEST("Copy constructor keeps flags", expectTrue, copy.test("ABC"));

		RegExp assigned;
		assigned = caseInsensitive;
		DRAIN_TEST("Assignment keeps flags", expectTrue, assigned.test("ABC"));

		// Assigning a string keeps the flags of the target
		assigned = std::string("xyz");
		DRAIN_TEST("String assignment keeps flags", expectTrue, assigned.test("XYZ"));

		// Extended syntax is the default; basic syntax (no REG_EXTENDED) treats '+' literally
		RegExp extended("a+");
		DRAIN_TEST("Extended by default: a+", expectTrue, extended.test("aaa"));
		RegExp basic("a+", 0);
		DRAIN_TEST("Basic syntax: a+ is literal, no match", expectFalse, basic.test("aaa"));
		DRAIN_TEST("Basic syntax: a+ is literal, match", expectTrue, basic.test("a+"));
	}

	// Copying
	{
		RegExp original("^[a-z]+$");

		RegExp copy(original);
		DRAIN_CHECK(expectEqual, copy.toStr(), "^[a-z]+$");
		DRAIN_TEST("Copy constructed: works", expectTrue, copy.test("abc"));

		RegExp assigned;
		assigned = original;
		DRAIN_CHECK(expectEqual, assigned.toStr(), "^[a-z]+$");
		DRAIN_TEST("Assigned: works", expectTrue, assigned.test("abc"));

		assigned = std::string("[0-9]+");
		DRAIN_TEST("Assigned from string", expectTrue, assigned.test("123"));
		DRAIN_TEST("Original unaffected", expectFalse, original.test("123"));
	}

}

int main(int argc, char **argv){

	if (argc == 2){
		if (strcmp(argv[1], "test") == 0){
			drain::getLog().setVerbosity(LOG_INFO);
			run_tests();
			return 0;
		}
	}

	if (argc==1){
		cout << "Usage: " << argv[0] << "<regexp> # Reports if ok as regexp\n";
		cout << "Usage: " << argv[0] << "<regexp> <string> # Reports if matches\n";
		cout << "Usage: " << argv[0] << "<regexp> <string> <replace> # Reports if matches\n";
		// cerr << "Example:\n  " << argv[0] << " '^.*(\\\\{[a-s]+\\\\}).*$'  'Testing {foo} content...'  '...and {test} as well'\n";
		cerr << "Example:\n  ";
		cerr << argv[0] << " '.*(data|dataset)([0-9]+)/(data|quality)([0-9]+)/?$' /dataset1/data4/quality2 \n";
		cerr << argv[0] << " '([[:alpha:]]{1,3})-([[:digit:]]{1,3})$' TAV-378 \n";
		cerr << argv[0] << " '^[ ]*(([-+]?[0-9]*)(\\.[0-9]+)?)([eE][-+]?[0-9]+)?[ ]*$' -123.456e+789 1357 hello  \n";
		// ^[ ]*[-+]?[0-9]*\.?[0-9]+([eE][-+]?[0-9]+)?[^0-9]*$
		return 0;
	}

	REG_EXTENDED;

	RegExp numberCheck("[[:digit:]]"); //  numberCheck("([0-9])");
	RegExp alphaCheck("[[:alpha:]]"); //  alphaCheck("[a-zA-Z]");
	RegExp nonAlphaCheck("[^[:alnum:]]"); //

	Logger mout(__FILE__);
	drain::getLog().setVerbosity(LOG_INFO);


	RegExp userExp;
	try {
		userExp.setExpression(argv[1]);
	}
	catch (const exception &e) {
		mout.warn(e.what());
		// std::cerr << e.what() << endl;
		// std::cerr << "Syntax error in RegExp:" << argv[1] << std::endl;
		mout.error("Syntax error in RegExp:", argv[1]);
		return 1;
	}

	if (argc == 2){
		mout.accept(DRAIN_LOG(userExp));
		// std::cout << "RegExp OK, '" << userExp << "'\n"; // requires TypeName<RegExp>
		return 0;
	}

	std::string s(argv[2]);
	std::string result;


	if (numberCheck.test(s)){
		mout.test("contains digits?");
		// std::cout << "- contains digits\n";
		numberCheck.replace(s, "*", result);
		mout.ok("replaced digits: ", result);
		// std::cout << "  --> replace digits:\n\t" << result << '\n';
	}

	if (alphaCheck.test(s)){
		mout.ok("contains alphabets");
	}
	//	std::cout << "- contains alphabets\n";

	if (nonAlphaCheck.test(s)){
		mout.ok("contains non-alphanumeric chars");
	}

	mout.note("Testing string '", s, "' with ", DRAIN_LOG(userExp),  "\n");
	// std::cout << "Testing string '" << s << "' with RegExp='" << userExp << "'\n";
	if (userExp.execute(s) != REG_NOMATCH){

		mout.accept(s);
		// std::cerr << "ACCEPTED\n";
		cerr << '\t' << 0 << " ==\t " << userExp.result[0] << '\n';
		for (std::size_t j = 1; j < userExp.result.size(); ++j) {
			cerr << '\t' << j << "  = \t'" << userExp.result[j] << "'\n";
		}
		std::cout << '\n';

		// Proceed to replace op, if argument issued.
		if (argc == 4){
			std::string rep(argv[3]);
			std::cout << "Replace with '" << rep << "':\n";
			userExp.replace(s, rep, result);
			std::cout << result << '\n';
			std::cout << '\n';
		}

	}
	else {
		mout.reject(s);
	}

	std::cout << '\n';



	/* These are for valgrind checks only
	 */
	numberCheck.setExpression("");
	numberCheck.setExpression("test");

	return 0;
}
