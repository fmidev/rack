/*

MIT License

Copyright (c) 2017 FMI Open Development / Markus Peura, first.last@fmi.fi

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

*/
/*
Part of Rack development has been done in the BALTRAD projects part-financed
by the European Union (European Regional Development Fund and European
Neighbourhood Partnership Instrument, Baltic Sea Region Programme 2007-2013)
*/

// Utility for displaying both the parameters and the arguments.
// #define DRAIN_CHECK(func, value, reference) { std::cerr << #value << " == " << #reference << "?\n"; drain::Test::func(value, reference); }
// #define DRAIN_CHECK_EXPECT(value, reference) { std::cerr << #value << " == " << #reference << "?\n"; drain::Test::expect(value, reference); }

#ifndef DRAIN_TEST

// Untitled: the argument source texts are passed to the test function, which shows
// them together with the evaluated values (the value is omitted if the text is a literal).
#define DRAIN_CHECK_1(func, value)            do { drain::Test::func(value, #value); std::cerr << '\n'; } while (0)
#define DRAIN_CHECK_2(func, value, reference) do { drain::Test::func(value, reference, #value, #reference); std::cerr << '\n'; } while (0)

/// Internal: selects _1 or _2 variant by counting data args (those after func, or after title+func).
#define DRAIN_CHECK_SELECT(_1, _2, MACRO_NAME, ...) MACRO_NAME
#define DRAIN_CHECK(func, ...) DRAIN_CHECK_SELECT(__VA_ARGS__, DRAIN_CHECK_2, DRAIN_CHECK_1)(func, __VA_ARGS__)

// Titled: the title describes the test, so only the evaluated values are shown.
// DRAIN_TEST(title, func, value) or DRAIN_TEST(title, func, value, reference)
#define DRAIN_TEST_1(title, func, value)            do { std::cerr << title << '\n'; drain::Test::func(value); std::cerr << '\n'; } while (0)
#define DRAIN_TEST_2(title, func, value, reference) do { std::cerr << title << '\n'; drain::Test::func(value, reference); std::cerr << '\n'; } while (0)
#define DRAIN_TEST(title, func, ...) DRAIN_CHECK_SELECT(__VA_ARGS__, DRAIN_TEST_2, DRAIN_TEST_1)(title, func, __VA_ARGS__)

// Code that should (or should not) throw an exception. The code is any statement(s) or expression, also with commas:
//   DRAIN_TEST_EXCEPTION("negative index", v.at(-1));
//   DRAIN_TEST_NO_EXCEPTION("valid index", v.at(0));
// The code is wrapped in a lambda capturing local variables by reference, hence it is evaluated inside try-catch.
#define DRAIN_TEST_EXCEPTION(title, ...)    do { std::cerr << title << '\n'; drain::Test::expectException([&](){ __VA_ARGS__; }, #__VA_ARGS__); std::cerr << '\n'; } while (0)
#define DRAIN_TEST_NO_EXCEPTION(title, ...) do { std::cerr << title << '\n'; drain::Test::expectNoException([&](){ __VA_ARGS__; }, #__VA_ARGS__); std::cerr << '\n'; } while (0)

// Special version for testing equality using string presentations
#define DRAIN_TEST_SSTR(title, value, reference) do { std::cerr << title << '\n'; \
	drain::Test::expectEqual(drain::sprinter(value).str(), reference, #value); \
	std::cerr << '\n'; } while (0)

#include <sstream>
#include <string>
#include <stdexcept>
#include <cstdlib>
#include <unistd.h> // isatty

#include "drain/Log.h"

#define PASSED "PASSED"

namespace drain {

/// Sets coloured (VT100) log output as the default in programs that include this header.
/**
 *  Only declarations and initializers are allowed outside functions, hence the effect is produced by the constructor
 *  of an inline (C++17) variable, run at program start-up. It sets only the flag \c Log::USE_VT100 , which is
 *  a constant-initialized static member, so the order of static initialization does not matter.
 *
 *  Colours are used only if the log (std::cerr) is a terminal, so that logs redirected to files or pipes
 *  stay plain text (easy to grep). Colours are also left out if the environment variable NO_COLOR is set.
 *  A program can still override the setting, for example: \code drain::Log::USE_VT100 = true; \endcode
 */
struct TestLogStyle {

	inline
	TestLogStyle(){
		if (isatty(STDERR_FILENO) && (std::getenv("NO_COLOR") == nullptr)){
			Log::USE_VT100 = true;
		}
	}

};

inline const TestLogStyle testLogStyle;

class Test {
public:

	/// Renders a tested argument. If its source text (expr) is just a literal, only the text is shown;
	/// otherwise "expr => value". Without expr, only the value.
	template <class T>
	static std::string describe(const T &value, const char *expr);

	/**
	 *  \param value - returned by a function
	 *  \param valueExpr - source text of the argument (set by DRAIN_CHECK)
	 */
	template <class T>
	static
	void expectTrue(const T & value, const char *valueExpr = ""){
		Logger mout(__FILE__, __FUNCTION__);
		mout.test(describe(value, valueExpr));
		if (!static_cast<bool>(value)){ // TODO std::boolalpha()
			mout.error("'", value, "'");
			// mout.error(" ");
			// std::cerr << __FUNCTION__ << " failed: " <<  value << std::endl;
			// throw std::runtime_error("test failed");
		}
		else {
			// mout.ok(value);
			mout.ok(PASSED);
			// std::cerr << "[ OK ]\n";
		}
	}

	/**
	 *  \param value - returned by a function
	 */
	template <class T>
	static
	void expectFalse(const T & value, const char *valueExpr = ""){
		Logger mout(__FILE__, __FUNCTION__);
		mout.test(describe(value, valueExpr));
		if (static_cast<bool>(value)){ // TODO std::boolalpha()
			mout.error(value);
			// std::cerr << __FUNCTION__ << " failed: " <<  value << std::endl;
			// throw std::runtime_error("test failed");
		}
		else {
			mout.ok(PASSED);
			// std::cerr << "[ OK ]\n";
		}
	}

	/**
	 *  \param value - data returned by a function
	 *  \param reference - the correct value
	 */
	template <class T1, class T2>
	static
	void expectEqual(const T1 & value, const T2 & reference, const char *valueExpr = "", const char *referenceExpr = ""){
		Logger mout(__FILE__, __FUNCTION__);
		mout.test(describe(value, valueExpr), " == ", describe(reference, referenceExpr));
		if (value != static_cast<T1>(reference)){
			mout.error(value, " != ", reference);
			// std::cerr << __FUNCTION__ << " failed: " << value << " != " << reference << std::endl;
			// throw std::runtime_error("test failed");
		}
		else {
			mout.ok(PASSED);
			// std::cerr << "[ OK ]\n";
		}
	}


	/**
	 *  \param value - data returned by a function
	 *  \param reference - the correct value
	 */
	template <class T1, class T2>
	static
	void expectNotEqual(const T1 & value, const T2 & reference, const char *valueExpr = "", const char *referenceExpr = ""){
		Logger mout(__FILE__, __FUNCTION__);
		mout.test(describe(value, valueExpr), " != ", describe(reference, referenceExpr));
		if (value == static_cast<T1>(reference)){
			mout.error(value, " != ", reference);
			// std::cerr << __FUNCTION__ << " failed: " << value << " != " << reference << std::endl;
			// throw std::runtime_error("test failed");
		}
		else {
			mout.ok(PASSED); // value);
			// std::cerr << "[ OK ]\n";
		}
	}

	/// Succeeds if calling \c code throws a std::exception (also the exceptions of Logger::error() are such).
	/**
	 *  \param code - a callable object (typically a lambda) containing the code to be tested; evaluated here, inside try-catch.
	 *  \param codeExpr - source text of the code (set by DRAIN_TEST_EXCEPTION)
	 *
	 *  Notice that the code cannot be given as an argument value like in expectEqual(): the argument would be evaluated
	 *  (and throw) before this function is called. Use macro DRAIN_TEST_EXCEPTION, which wraps the code in a lambda.
	 */
	template <class F>
	static
	void expectException(F code, const char *codeExpr = ""){
		Logger mout(__FILE__, __FUNCTION__);
		mout.test("exception expected: ", codeExpr);
		try {
			code();
		}
		catch (const std::exception & e) {
			mout.ok(PASSED, ", exception: ", e.what());
			return;
		}
		catch (...) {
			mout.ok(PASSED, ", exception of non-std type");
			return;
		}
		mout.error("no exception raised by: ", codeExpr);
	}

	/// Succeeds if calling \c code does not throw (any exception is reported as a failure).
	template <class F>
	static
	void expectNoException(F code, const char *codeExpr = ""){
		Logger mout(__FILE__, __FUNCTION__);
		mout.test("no exception expected: ", codeExpr);
		try {
			code();
		}
		catch (const std::exception & e) {
			mout.error("exception raised by: ", codeExpr, ": ", e.what());
			return;
		}
		catch (...) {
			mout.error("exception of non-std type raised by: ", codeExpr);
			return;
		}
		mout.ok(PASSED);
	}


};

/// Renders a tested argument. If its source text (expr) is just a literal, only the text is shown;
/// otherwise "expr => value". Without expr, only the value.
template<class T>
inline std::string Test::describe(const T &value, const char *expr) {
	std::stringstream sstr;
	sstr << std::boolalpha << value;
	const std::string rendered = sstr.str();
	if ((expr == nullptr) || (*expr == '\0')) {
		return rendered;
	}
	if ((rendered == expr) || (('"' + rendered + '"') == expr)) {
		return expr;
	}
	return std::string(expr) + " => " + rendered;
}

} // ::drain


#endif // DRAIN_TEST

