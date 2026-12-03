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

#define DRAIN_CHECK_1(func, value)           { std::cerr << #func << '(' << #value << ')' << '\n'; drain::Test::func(value); }
#define DRAIN_CHECK_2(func, value, reference){ std::cerr << #func << '(' << #value << ',' << ' ' << #reference << ')' << '\n'; drain::Test::func(value, reference); }

/// Internal: selects _1 or _2 variant by counting data args (those after func, or after title+func).
#define DRAIN_CHECK_SELECT(_1, _2, MACRO_NAME, ...) MACRO_NAME
#define DRAIN_CHECK(func, ...) DRAIN_CHECK_SELECT(__VA_ARGS__, DRAIN_CHECK_2, DRAIN_CHECK_1)(func, __VA_ARGS__); std::cerr << '\n';

/// Titled variants: DRAIN_TEST(title, func, value) or DRAIN_TEST(title, func, value, reference)
#define DRAIN_TEST_1(title, func, value)            { std::cerr << title << ": " << #func << '(' << #value << ')' << '\n'; drain::Test::func(value); }
#define DRAIN_TEST_2(title, func, value, reference) { std::cerr << title << ": " << #func << '(' << #value << ',' << ' ' << #reference << ')' << '\n'; drain::Test::func(value, reference);}
#define DRAIN_TEST(title, func, ...) DRAIN_CHECK_SELECT(__VA_ARGS__, DRAIN_TEST_2, DRAIN_TEST_1)(title, func, __VA_ARGS__); std::cerr << '\n';

#include "drain/Log.h"

#define PASSED "PASSED"

namespace drain {

class Test {
public:

	// const std::string PASSED = "PASSED";

	/**
	 *  \param value - returned by a function
	 */
	template <class T>
	static
	void expectTrue(const T & value){
		Logger mout(__FILE__, __FUNCTION__);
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
	void expectFalse(const T & value){
		Logger mout(__FILE__, __FUNCTION__);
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
	void expectEqual(const T1 & value, const T2 & reference){
		Logger mout(__FILE__, __FUNCTION__);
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
	void expectNotEqual(const T1 & value, const T2 & reference){
		Logger mout(__FILE__, __FUNCTION__);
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

	/**
	 *  \param value - returned by a function
	 */
	template <class T>
	static
	void expectException(const T & value){
		Logger mout(__FILE__, __FUNCTION__);
		try {
			// TODO: ?
		}
		catch (const std::exception & e) {
			return;
		}

		mout.error("Value ", value, " raised no exception");

	}


};



} // ::drain


#endif // DRAIN_TEST

