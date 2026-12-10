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
 REQUIRE: drain/{Caster,Castable,FlexibleVariable,Log,RegExp,Reference,Sprinter,StringTools,TextStyleVT100,TypeUtils,Variable,VariableBase}.cpp
 REQUIRE: drain/util/{FileInfo,StyleXML,XML,TreeXML}.cpp
 RES.QUIRE: drain/image/{AlignSVG,AlignAnchorSVG,TransformSVG,TreeSVG}.cpp

g ++ -I. drain/examples/TreeSVG-example.cpp drain/util/{Log,Caster,Castable,JSONwriter,RegExp,StringTools,TreeXML}.cpp   drain/image/TreeSVG.cpp  -o TreeSVG-example
 */
#include <iostream>
#include <cassert>

#define VT100
#include <drain/Log.h>

#include <drain/Type.h>
//#include <drain/util/Output.h>
#include <drain/util/BeanLike.h>
#include <drain/util/Units.h>


// #include <drain/Variable.h>
// #include <drain/Reference.h>
#include <drain/FlexibleVariable.h>

namespace drain {

class ParameterBase {

public:

	inline
	ParameterBase(){};

	virtual inline
	~ParameterBase(){};

	enum Unitless {
		UNDEFINED=0,
		DEFAULT=1,
		SCALAR=1,
	};

	virtual
	const std::string & getName() const = 0;

	virtual
	const std::string & getDescription() const = 0;

	virtual
	const std::string & getUnit() const = 0;

	virtual
	void setUnit(const std::string & unit) = 0;

};

DRAIN_ENUM_DICT(ParameterBase::Unitless);
DRAIN_ENUM_OSTREAM(ParameterBase::Unitless);

DRAIN_ENUM_DICT(ParameterBase::Unitless) = {
		{"?", ParameterBase::Unitless::UNDEFINED},
		{"", ParameterBase::Unitless::SCALAR},
		{"", ParameterBase::Unitless::DEFAULT},
};

/**
 *   See also: Bean ?
 */
// template <class U=ParameterBase::Unitless>
class Parameter : protected ParameterBase, public FlexibleVariable {

public:

	// typedef drain::Enum<U> unit_enum_t;

	inline
	Parameter(const std::string & name=0, const std::string & description=0) :
		name(name), description(description){}

	// typedef drain::Enum<U> unit_t;
	template <class T>
	Parameter & operator=(const T & x){
		assign(x);
		return *this;
	}

	template <class T>
	inline
	bool operator==(const T & x) const {
		return FlexibleVariable::operator==(x);
	}

	inline
	bool operator==(const Parameter & x) const {
		return FlexibleVariable::operator==((const FlexibleVariable &) x);
	}


	inline
	void setUnit(const std::string & s){
		unit = s; // unit_enum_t::dict.getValue(s);
	};

	inline
	void setUnit(const char *s){
		unit = s; // unit_enum_t::dict.getValue(s);
	};

	/*
	inline
	void setUnit(U u){
		unit = u;
	};

	virtual inline
	const std::string & getUnit() const override {
		return unit_enum_t::dict.getKey(unit);
	};
	*/
	inline
	const std::string & getUnit() const {
		return unit;
	};

	virtual // , const SprinterLayout & layout
	void toStream(std::ostream & ostr) const {
		FlexibleVariable::toStream(ostr, outputSeparator);
		ostr << unit;
	}


	virtual
	const std::string & getName() const {
		return name;
	};


	virtual
	const std::string & getDescription() const {
		return description;
	};


protected:

	std::string name;
	std::string description;
	std::string unit;

};

// template <class U>
// class ParameterLayout Sprinter::pythonLayout("[,]", "{,}",  "(,)", "\"\"", "''", ":");

// template <class U>
inline
std::ostream & operator<<(std::ostream & ostr, const Parameter &p){ // <U>
	p.toStream(ostr);
	return ostr;
	//return Sprinter::toStream(ostr, (const drain::Castable &) p, Sprinter::jsLayout);
};

/*
template <>
inline
std::ostream & Sprinter::toStream(std::ostream & ostr, const Parameter & v, const SprinterLayout & layout){
	return Sprinter::toStream(ostr, (const drain::Castable &) v, layout);
};
*/
// template <class U>
class ParameterList : public std::list<std::pair<std::string,Parameter> > {

public:

	typedef std::string key_t;
	typedef Parameter value_t;

	typedef std::pair<key_t,value_t> entry_t;
	typedef std::list<entry_t> container_t;
	typedef std::list<value_t> valuelist_t;
	typedef std::list<key_t>   keylist_t;

	ParameterList() : separator(','){};

	ParameterList(const ParameterList & d) : separator(d.separator){};

	ParameterList(std::initializer_list<entry_t> d) : std::list<entry_t>(d), separator(','){
	};


	virtual
	~ParameterList(){};




	entry_t & add(const key_t & key, const value_t & value){
		this->push_back(entry_t(key, value));
		return this->back();
	}

	/// Replaces existing or adds
	entry_t & set(const key_t & key, const value_t & value){

		for (entry_t & entry: *this){
			if (entry.first == key){
				entry.second = value;
				return entry;
			}
		}

		// else...
		return add(key, value);
		// this->push_back(entry_t(key, value));
		// return this->back();
	}


	const value_t & operator[](const key_t & key) const {
		return getValue(key);
	}

	/* dict
	const V & operator()(const V & value) const {
		return getKey(value);
	}
	*/





	inline
	bool hasKey(const key_t & key) const {
		return (findByKey(key) != this->end());
	}

	/// Given a key, return the first value associated with it.
	inline
	bool hasValue(const value_t & value) const {
		return (findByValue(value) != this->end());
	}


	/// Given a key, return the first value associated with it.
	const value_t & getValue(const key_t & key, bool lenient=true) const {
		typename container_t::const_iterator it = findByKey(key);
		if (it != this->end())
			return it->second;
		else if (lenient){
			static value_t empty;
			return empty;
		}
		else {
			drain::Sprinter::sequenceToStream(std::cerr, getList(), Sprinter::lineLayout);
			throw std::runtime_error(drain::StringBuilder<>(" key '", key, "' not found"));
		}
	}

	/// Identity mapping useful for type deduction of template arguments in functions.
	/**
	 *   Consider setProperty(const T & prop) supporting both enum and string argument, for example.
	const V & getValue(const V & value) const {
		return value;
	}
	 */

	/// Given a value, return the first key associated with it.
	const key_t & getKey(const value_t & value, bool lenient=true) const {
		typename container_t::const_iterator it = findByValue(value);
		if (it != this->end())
			return it->first;
		else if (lenient){
			static key_t empty;
			return empty;
		}
		else {
			/* keep this
			for (const auto & entry: *this){
				std::cerr << "'" << entry.first << "' = '" << entry.second << "'\n";
			}
			*/
			drain::Sprinter::sequenceToStream(std::cerr, getList(), Sprinter::lineLayout);
			throw std::runtime_error(drain::StringBuilder<>(" value '", value, "' not found"));
		}
	}


	const keylist_t & getKeys() const {

		#pragma omp critical
		{
			keyList.clear();
			getKeys(keyList);
		}
		return keyList;
	}

	void getKeys(keylist_t & l) const {
		for (const entry_t & entry: *this){
			l.push_back(entry.first);
		}
	}


	const valuelist_t & getValues() const {

		#pragma omp critical
		{
			valueList.clear();
			for (const entry_t & entry: *this){
				valueList.push_back(entry.second);
			}
		}
		return valueList;
	}

	void getValues(keylist_t & l) const {
		for (const entry_t & entry: *this){
			l.push_back(entry.second);
		}
	}

	inline
	const container_t & getList() const {
		return *this;
	}

	char separator;

protected:

	typename container_t::const_iterator findByKey(const key_t & key) const {
		for (typename container_t::const_iterator it = this->begin(); it != this->end(); ++it){
			if (it->first == key){
				return it;
			}
		}
		return this->end();
	}


	typename container_t::const_iterator findByValue(const value_t & value) const {
		for (typename container_t::const_iterator it = this->begin(); it != this->end(); ++it){
			if (it->second == value){
				return it;
			}
		}
		return this->end();
	}

	mutable
	keylist_t keyList;

	mutable
	valuelist_t valueList;


};



}


using namespace std;



using namespace drain;




/*
void fct(drain::image::NodeSVG & node, const std::initializer_list<Variable::init_pair_t > &l){

	drain::FlexVariableMap m;
	drain::SmartMapTools::setValues(m, l);
	std::cout << m  << '\n';

	node.set(l);
}
*/
namespace drain {

namespace image {

enum UnitsSVG {
	UNDEFINED=0,
	SCALAR=1,
	PIXELS=10,
	DEFAULT=PIXELS,
	METERS=11,
	POINTS=12,
};

DRAIN_ENUM_OSTREAM(UnitsSVG);

}

DRAIN_ENUM_DICT(image::UnitsSVG);

DRAIN_ENUM_DICT(image::UnitsSVG) = {
		{"",   image::UnitsSVG::SCALAR},
		{"px", image::UnitsSVG::PIXELS},
		{"m",  image::UnitsSVG::METERS},
		{"pt", image::UnitsSVG::POINTS},
};

}

int main(int argc, char **argv){

	drain::Logger mout(__FILE__, __FUNCTION__);
	drain::getLog().setVerbosity(LOG_INFO);

	//Parameter<drain::image::UnitsSVG> p;
	/*
	Parameter p;

	p = 123;
	p.setUnit("");
	std::cout << p;
	// p.setUnit(drain::image::UnitsSVG::SCALAR);
	std::cout << p;
	// p.setUnit(drain::image::UnitsSVG::PIXELS);
	std::cout << p;
	p.setUnit("px");
	std::cout << p;
	*/

	return 0;
}


/*
 *
template <class K, class V>
class ParameterList : public std::list<std::pair<K, V> > {

public:

	typedef K key_t;
	typedef V value_t;

	typedef std::pair<K, V> entry_t;
	typedef std::list<entry_t> container_t;

	typedef std::list<key_t>   keylist_t;
	typedef std::list<value_t> valuelist_t;


	ParameterList() : separator(','){};

	ParameterList(const ParameterList & d) : separator(d.separator){};

	ParameterList(std::initializer_list<entry_t> d) : std::list<entry_t>(d), separator(','){
	};


	virtual
	~ParameterList(){};




	entry_t & add(const K & key, const V & value){
		this->push_back(entry_t(key, value));
		return this->back();
	}

	/// Replaces existing or adds
	entry_t & set(const K & key, const V & value){

		for (entry_t & entry: *this){
			if (entry.first == key){
				entry.second = value;
				return entry;
			}
		}

		// else...
		return add(key, value);
		// this->push_back(entry_t(key, value));
		// return this->back();
	}


	const V & operator[](const K & key) const {
		return getValue(key);
	}


	inline
	bool hasKey(const K & key) const {
		return (findByKey(key) != this->end());
	}

	/// Given a key, return the first value associated with it.
	inline
	bool hasValue(const V & value) const {
		return (findByValue(value) != this->end());
	}


	/// Given a key, return the first value associated with it.
	const V & getValue(const K & key, bool lenient=true) const {
		typename container_t::const_iterator it = findByKey(key);
		if (it != this->end())
			return it->second;
		else if (lenient){
			static V empty;
			return empty;
		}
		else {
			drain::Sprinter::sequenceToStream(std::cerr, getList(), Sprinter::lineLayout);
			throw std::runtime_error(drain::StringBuilder<>(" key '", key, "' not found"));
		}
	}



	/// Given a value, return the first key associated with it.
	const K & getKey(const V & value, bool lenient=true) const {
		typename container_t::const_iterator it = findByValue(value);
		if (it != this->end())
			return it->first;
		else if (lenient){
			static K empty;
			return empty;
		}
		else {
			drain::Sprinter::sequenceToStream(std::cerr, getList(), Sprinter::lineLayout);
			throw std::runtime_error(drain::StringBuilder<>(" value '", value, "' not found"));
		}
	}


	const keylist_t & getKeys() const {

		#pragma omp critical
		{
			keyList.clear();
			getKeys(keyList);
		}
		return keyList;
	}

	void getKeys(keylist_t & l) const {
		for (const entry_t & entry: *this){
			l.push_back(entry.first);
		}
	}


	const valuelist_t & getValues() const {

		#pragma omp critical
		{
			valueList.clear();
			for (const entry_t & entry: *this){
				valueList.push_back(entry.second);
			}
		}
		return valueList;
	}

	void getValues(keylist_t & l) const {
		for (const entry_t & entry: *this){
			l.push_back(entry.second);
		}
	}

	inline
	const container_t & getList() const {
		return *this;
	}

	char separator;

protected:

	typename container_t::const_iterator findByKey(const K & key) const {
		for (typename container_t::const_iterator it = this->begin(); it != this->end(); ++it){
			if (it->first == key)
				return it;
		}
		return this->end();
	}

	mutable
	keylist_t keyList;

	mutable
	valuelist_t valueList;


};

 *
 */
