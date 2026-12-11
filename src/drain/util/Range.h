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
/*
 * Rectangle.h
 *
 *  Created on: Sep 9, 2010
 *      Author: mpeura
 */

#ifndef DRAIN_RANGE_H_
#define DRAIN_RANGE_H_

//#include <ostream>
//
//#include <utility>

#include <algorithm>

#include <drain/UniTuple.h>

namespace drain {



/// A pair of values: the first (start, min) and the second (stop, max) one.
/**
 *  The order is not enforced: min <= max is not required. By design, an inverse range (min > max) is allowed;
 *  for example, the direction of change of a fuzzy step (slope) is communicated by the order of its range.
 *
 *  DOUBLE NAMING: the same two elements are accessible with two pairs of names (references to the same values):
 *  - \c min and \c max : the original (legacy) names, widely used. They are misleading for an inverse range,
 *    because then \c min is greater than \c max .
 *  - \c start and \c stop : the names that do not suggest ordering. Preferred in new code, especially if the
 *    direction matters. Not \c end , because that would hide UniTuple::end() (an iterator), and not \c begin  either.
 *    (Compare Python: slice(start, stop).)
 *  The functions getMin() and getMax() return the true minimum and maximum, whichever the order of the elements is.
 */
template <class T>
class Range : public UniTuple<T,2> {
public:

	/// The first element. Legacy name of \c start .
	T & min;
	/// The second element. Legacy name of \c stop .
	T & max;

	/// The first element: the beginning of the range, or the starting point of a change. Same as \c min .
	T & start;
	/// The second element: the end of the range, or the final point of a change. Same as \c max .
	T & stop;

	/// Default constructor.
	Range(T min=T(), T max=T()) :
		UniTuple<T,2>(min, max), min((*this)[0]), max((*this)[1]), start((*this)[0]), stop((*this)[1]) {
	};

	/// Copy constructor.
	Range(const Range<T> & r) :
		UniTuple<T,2>(r.tuple()), min((*this)[0]), max((*this)[1]), start((*this)[0]), stop((*this)[1]) {
	};

	/// Copy constructor variants
	template <class T2>
	Range(const Range<T2> & r) :
		UniTuple<T,2>(r.tuple()), min((*this)[0]), max((*this)[1]), start((*this)[0]), stop((*this)[1]) {
	}

	// Reference (parasite)
	template <size_t N>
	Range(drain::UniTuple<T,N> & tuple, size_t i) :
		drain::UniTuple<T,2>(tuple, i), // start in new pos!
		min(this->next()),max(this->next()), start(this->min), stop(this->max){
	}


	/// Default assignment operator

	Range & operator=(const Range<T> & range){
		this->set(range);  // 2024/09/!!
		return *this;
	};



	Range & operator=(const UniTuple<T,2> & range){
		this->set(range); // 2024/09/!!
		//this->set(range);
		return *this;
	};


	Range<T> & operator=(T x){
		this->set(x, x);
		return *this;
	};

	/// Returns the smaller of the elements, whichever is the first.
	inline
	T getMin() const {
		return std::min(this->min, this->max);
	}

	/// Returns the greater of the elements, whichever is the first.
	inline
	T getMax() const {
		return std::max(this->min, this->max);
	}

	inline
	bool empty() const {
		return (this->min == this->max);
	}


	inline
	bool contains(T x) const {
		return (this->min <= x) && (x <= this->max);
	}

	inline
	bool limit(T x) const {
		if (x < this->min)
			return this->min;
		else if (x > this->max)
			return this->max;
		else
			return x;
	}

	// Returns (max - min) which may be negative if max
	inline
	T width() const {
		return this->max - this->min;
	}

	// Returns abs(max - min).
	inline
	T span() const {
		if (this->max > this->min)
			return this->max - this->min;
		else
			return this->min - this->max;
	}

	// NEW
	inline
	void insert(T x) {
		if (this->min <= this->max){
			if (x < this->min){
				this->min = x;
			}
			else if (x > this->max){
				this->max = x;
			}
		}
		else {
			// "start collecting"
			this->min = this->max = x;
		}
	}

};

/*
template <class T>
std::ostream & operator<<(std::ostream & ostr, const Range<T> & r){
	ostr << r.min << ':' << r.max;
	return ostr;
}
*/

DRAIN_TYPENAME_T(Range,T);


template <typename T>
class SteppedRange : public UniTuple<T,3> {

public:

	typedef Range<T> range_t;
	T & step;
	range_t range;

	SteppedRange(T step=1, T min=0, T max=0) : UniTuple<T,3>(step, min, max),
			step(this->next()), range(this->tuple(),1) {
	}

	SteppedRange(const SteppedRange & range) : UniTuple<T,3>(range),
			step(this->next()), range(this->tuple(),1) {
	}

	inline
	SteppedRange & operator=(const SteppedRange & range){
		this->set(range.tuple());
		return *this;
	}


};

DRAIN_TYPENAME_T(SteppedRange,T);

} // namespace drain


#endif /* RECTANGLE_H_ */

