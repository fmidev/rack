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
REQUIRE: drain/{Caster,Castable,Log,RegExp,Reference,Sprinter,StringTools,TextStyleVT100,TypeUtils,Variable,VariableBase}.cpp
REQUIRE: drain/util/{BeanLike,FunctorBank,Output}.cpp
REQUIRE: drain/image/Window.cpp

  YRANGE=-1:1 gnuplot-simple.sh fuzzy.dat; xv out.png

  SEE ALSO: Fuzzy- xample

 */
#include <iostream>

#include <drain/Sprinter.h>

#include <drain/util/Fuzzy.h>
#include <drain/util/FunctorBank.h>
#include <drain/util/FunctorPack.h> // Remap
#include <drain/util/Range.h>
#include <drain/util/Output.h>

#include <drain/image/Window.h>

using namespace std;
using namespace drain;


// Revised, simplified version of Bank, without resolve (string vs T ambiguity)
// See LocalFunctorBank @ FunctorDetectorOp
/**
 *  Supports using also type_info as keys, with KK= const type_info
 *
 *  \tparam K  public key
 *  \tparam KK internal key - but can be anything non-temporary extracted from K
 */
template <class T, class K, class KK=K>
class LocalBankOLD : protected std::map<KK, ClonerBase<T> *> {

public:

	/// Public key type. (Key type used in the public interface.)
	typedef K key_t;

	/// Internal key type. (Key type used internally.)
	typedef KK truekey_t;

	/// Base type of cloned objects.
	typedef T value_t;

	///
	typedef ClonerBase<T> cloner_t;

	/// Base class
	typedef std::map<KK, cloner_t *> map_t;

	/// For enumerating keys. @see getKeys().
	//typedef std::set<K> key_set_t;
	inline
	LocalBankOLD(){
	}

	virtual inline
	~LocalBankOLD(){
	}

	// Placeholder for static (see below)
	struct bank_id {
	};

	template <class D>
	static
	Cloner<T,D> & getCloner(){
		//static Cloner<T,D> & cloner = Static::get<Cloner<T,D>, bank_id>();
		// NOTE: this cloner is "owned" by this bank, hence destructed with it as well.
		static Cloner<T,D> cloner; // = Static::get<Cloner<T,D>, bank_id>();
		return cloner;
	}

	/// Default implementation.
	/**
	 *    Must be specialized if KK != K
	 */
	inline
	typename map_t::const_iterator retrieve(const K & key) const {
		return this->find(key);
	}

	/// Default implementation.
	/**
	 *    Must be specialized if KK != K
	 */
	inline
	typename map_t::iterator retrieve(const K & key) {
		return this->find(key);
	}


	/// Adds class D as an internal instance.
	/**
	 *  For each class D, a single static instance is created.
	 *
	 *  It is allowed to adding a class repeatedly with different keys.
	 *
	 *  Changing static to external instance and vice versa causes a warning.
	 */
	template <class D>
	D & add(const K & key){
		Cloner<T,D> & cloner = getCloner<D>();
		(*this)[key] = & cloner;
		return cloner.src;
	}



	/// Check if a cloner is defined for this key.
	inline
	bool has(const K & key) const {
		return (this->retrieve(key) != this->end());
	}

	/// Return a copy of the base instance.
	inline
	T & clone(const K & key) const {
		typename map_t::const_iterator it = this->retrieve(key);
		if (it != this->end()){
			return it->second->getCloned();
		}
		else {
			throw std::runtime_error(resolve(key) + '[' + key + "]: no such entry");
		}
	}

	/// Returns the base instance.
	inline
	const T & get(const K & key) const {
		typename map_t::const_iterator it = this->retrieve(key);
		if (it != this->end()){
			return it->second->getSource();
		}
		else {
			throw std::runtime_error(drain::StringBuilder<':'>(__FILE__, __FUNCTION__, " key not found", key));
		}
	}

	/// Returns the base instance.
	inline
	T & get(const K & key){
		typename map_t::iterator it = this->retrieve(key);
		if (it != this->end()){
			return it->second->getSource();
		}
		else {
			// TODO: key to stream
			//throw std::runtime_error(drain::StringBuilder<':'>(__FILE__, __FUNCTION__, " key not found", key));
			throw std::runtime_error(drain::StringBuilder<':'>(__FILE__, __FUNCTION__, " key not found"));
			// throw std::runtime_error(resolve(key) + '[' + key + "]: no such entry");
		}
	}


	/// Return the internal static entry.
	/*
	 *  This method is useful if one wants to first set parameters of the
	 *  source and the create clones of it.
	 *
	 */
	inline
	cloner_t & getCloner(const K & key) const {
		typename map_t::const_iterator it = this->retrieve(key);
		if (it != this->end()){
			return *(it->second);
		}
		else {
			throw std::runtime_error("no such entry");
		}
	}


	// Bad. Pointers..
	/*
	inline
	const map_t & getMap() const{
		return *this;
	}
	*/


	void toStream(std::ostream & ostr = std::cout) const {

		// displays keys that are pointers...
		for (const auto & entry: *this) {
			ostr << entry.first << ':' << entry.second->getSource() << '\n';
		}


		//std::cout << it->first << ' ' << it->second->getSource() << '\n';
	}


};

typedef LocalBankOLD<UnaryFunctor, type_info, const type_info *> FunctorBankBase;

template <>
FunctorBankBase::const_iterator FunctorBankBase::retrieve(const FunctorBankBase::key_t & key) const {
	return this->find(& key);
}

template <>
FunctorBankBase::iterator FunctorBankBase::retrieve(const FunctorBankBase::key_t & key){
	return this->find(& key);
}

// Yeah, partial realization
template <>
template <class D>
D & FunctorBankBase::add(const FunctorBankBase::key_t & key){
	Cloner<FunctorBankBase::value_t,D> & cloner = getCloner<D>();
	(*this)[& key] = & cloner;
	return cloner.src;
}

class LocalFunctorBank : public FunctorBankBase {

public:

	template <class D>
	D & add(){
		return FunctorBankBase::add<D>(typeid(D));
	}

};

int main(int argc, char **argv){

	FunctorBank & functorBank = getFunctorBank();

	// FunctorBank::map_t::value_type mpair;
	drain::image::WindowConfig conf(5,7);
	//std::cout << "WindowConfig-xx: " << conf << std::endl;

	functorBank.getCloner<drain::RemappingFunctor>().getSource().setParameter("toValue", 1.0);

	// std::cout << functorBank.getCloner<drain::RemappingFunctor>().getCloned() << std::endl;

	// std::map<const type_info *, ClonerBase<UnaryFunctor> *> bonk;
	// static Cloner<UnaryFunctor,FuzzyBell<double>> bellCloner;
	// bonk[& typeid(int)] = & bellCloner;

	// LocalBankOLD<UnaryFunctor, type_info> bonk;

	//CBank bonk;
	//bonk.add<drain::FuzzyBell2<double> >(typeid(drain::FuzzyBell2<double>));

	LocalFunctorBank bonk;
	bonk.add<drain::FuzzyBell2<double> >();
	bonk.add<drain::FuzzyBell<double> >();
	bonk.toStream(std::cout);
	//bonk.get(typeid (drain::FuzzyBell<double>) );
	drain::UnaryFunctor & functor = bonk.get(typeid (drain::FuzzyBell<double>) );
	std::cout << functor.getName()  << ' ' << functor.getParameters() << '\n';
	// UNUSED: drain::UnaryFunctor & functor2 = bonk.getCloner(typeid (drain::FuzzyBell<double>) ).getCloned();


	// Bank<UnaryFunctor, type_info> bonk;
	//CBank::const_iterator it = bonk.get<FuzzyBell>();

	if ((argc == 1)||(argc > 6)){

		const FunctorBank::map_t & m = functorBank.getMap();

		std::cerr << "Demonstrates FunctorBank by calling a desired functor with a parameter.\n";
		std::cerr << "Usage:\n  " << argv[0] << " <functor>[:<parameters>][,<functor2>[:<parameters>]...] <xrange> [<yrange> <samples> <filename>]\n\n";

		std::cerr << "Examples: \n";
		std::cerr << '\t' << argv[0] << "  FuzzyBell:10:5m  100.0 \n\n";
		std::cerr << "Examples: \n";
		std::cerr << '\t' << argv[0];
		char separator = ' ';
		for (FunctorBank::map_t::const_iterator it = m.begin(); it!=m.end(); ++it){
			if (!it->first.empty()){ // skip identity functor
				std::cerr << separator << it->first;
				separator = ',';
			}
		}
		std::cerr << " -2.0:+2.0 -1.0:1.0 40  # out.dat \n\n";

		std::cerr << "Available functors:\n";
		for (FunctorBank::map_t::const_iterator it = m.begin(); it!=m.end(); ++it){
			//std::cerr << "'" << it->first << "'\t" << it->second.get() << endl;
			const Functor & f = it->second->getSource();
			std::cerr << "" << it->first << "\t" << f.getName() << ' ' << f.getParameters() << " (" << f.getDescription() << ')' << '\n';
		}


		for (FunctorBank::map_t::const_iterator it = m.begin(); it!=m.end(); ++it){
			//if (!it->first.empty()){ // skip identity functor
			std::cerr << it->first << "...";
			//separator = ',';
			drain::image::WindowConfig conf(5,7);
			conf.setFunctor(it->first);

			conf.functorParameters.importCastableMap(it->second->getSource().getParameters());
			//UnaryFunctor & ftor = conf.getFunctorName() << ;
			//std::cerr << " --> "<< conf.frame << conf.getFunctor().getName() << '\n';
			//conf.g
			std::cerr << " --> " << ' ' << conf.getFunctorName() <<  ':' <<  conf.getFunctorParams() << std::endl; //
			//operator<<(std::cerr, conf);
			//}
			//std::cerr << it->first << ":" << conf << std::endl;
		}

		std::cerr << "\nUniCloner<UnaryFunctor> demo: \n";

		drain::LocalCloner<UnaryFunctor> unicloner(functorBank);

		UnaryFunctor &  eka = unicloner.getCloned("FuzzyStepsoid");
		std::cerr << eka << '\n';
		UnaryFunctor & toka = unicloner.getCloned<drain::FuzzyTriangle<double> >();
		std::cerr << toka << '\n';

		return 1;
	}

	std::string ftorSetup;
	// X range:
	Range<double> xrange(-1.0,+1.0);
	// Y Range not used here, but in plotting the data.
	Range<double> yrange(-1.0,+1.0);
	int count = 100;
	std::string filename("-");
	//float value    = -1.0;
	//float valueEnd = +1.0;

	switch (argc) {
	case 6:
		filename = argv[5];
		// no break
	case 5:
		count = atoi(argv[4]);
		// no break
	case 4:
		StringTools::split2(argv[2], yrange.min, yrange.max, ":");
		// no break
	case 3:
		StringTools::split2(argv[2], xrange.min, xrange.max, ":");
		// range.min = atof(argv[2]);
		// no break
	case 2:
		ftorSetup = argv[1];
		break;
	default:
		std::cerr << argc <<  " args?\n";
		return 1;
		break;
	}

	drain::Output output(filename);
	std::ostream &ostr = output;


	// STEP 1: retrieve desired functors, and print header.
	//const string ftorSetup(argv[1]);
	list<UnaryFunctor *> ftors;
	size_t iStart = 0;
	size_t iParamStart = 0;
	size_t iNext = 0;
	const size_t iEnd = ftorSetup.length();
	ostr << "# x ";
	do {

		iNext = ftorSetup.find(',', iStart);
		if (iNext == string::npos)
			iNext = iEnd;

		const string ftorStr = ftorSetup.substr(iStart, iNext-iStart);

		iParamStart = ftorStr.find(':');
		const bool PARAMS = (iParamStart != string::npos);

		const string ftorName   = PARAMS ? ftorStr.substr(0, iParamStart) : ftorStr;
		const string ftorParams = PARAMS ? ftorStr.substr(iParamStart+1) : "";

		ostr << ftorName;
		if (!ftorParams.empty())
			ostr << '(' << ftorParams << ')';
		ostr << ' ';

		try {
			UnaryFunctor *ftor = &functorBank.clone(ftorName); // Clone better, if same ftor with different params!
			// = & functorBank.get(ftorName).get();
			ftor->setParameters(ftorParams, '=', ':');
			ftors.push_back(ftor);
			//cerr << ftor->getName() << ' ' << ftor->getParameters() << '\n' ;
		}
		catch (const std::exception & e){
			std::cerr << "Functor not found: " << e.what() << '\n';
		}

		iStart = iNext+1;
	}
	while (iNext < iEnd);

	ostr << '\n';


	// Debugging / Logging
	for (list<UnaryFunctor *>::iterator it = ftors.begin(); it != ftors.end(); ++it){
		UnaryFunctor & ftor = *(*it);
		std::cerr << "# " <<  ftor.getName() << ' ' << ftor.getParameters() << '\n';
		//cerr << ftor.getName() << ' ' << ftor.getParameters() << '\n' ;
	}


	// STEP 2: set range and sampling resolution

	// STEP 3: print the data (for plotting with gnuplot etc.)
	double x;
	const float scale = (xrange.max - xrange.min) / static_cast<float>(count);
	for (int i = 0; i <= count; ++i) {
		x = xrange.min + scale * static_cast<float>(i) ;
		ostr << x;
		for (list<UnaryFunctor *>::iterator it = ftors.begin(); it != ftors.end(); ++it){
			UnaryFunctor & ftor = *(*it);
			ostr << '\t' << ftor(x);
		}
		ostr << '\n';
	}

	if (filename == "-")
		filename = "out.dat";

	std::cout << "# Consider: \n#\t";
	std::cout << "XRANGE=" << xrange.min << ':' << xrange.max << " gnuplot-simple.sh " << filename << "; display out.png \n";
	std::cout << "XRANGE=" << xrange.min << ':' << xrange.max << " YRANGE=" << yrange.min << ':' << yrange.max << " gnuplot-simple.sh " << filename << "; display out.png \n";

	return 0;
}
