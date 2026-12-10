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

/// Example of Expectation Maximisation
/**   //
 * REQUIRE: drain/{Caster,Castable,RegExp,Sprinter,StringTools,TextStyleVT100,TypeUtils,Variable,VariableBase,Log}.cpp
	g ++ -I. drain/examples/EM-example.cpp  drain/util/{Caster,Castable,JSONwriter,StringTools,RegExp,Variable,Log}.cpp -o EM-example
 */
#include <iostream>
#include <vector>
#include <list>
#include <set>
#include <cmath>

#include <drain/Variable.h>

using namespace std;

typedef vector<double> vectorD;
typedef list<vectorD> vectorData;


namespace drain {


/// Risk of conflicts?
template <class T>
ostream & operator<<(ostream & ostr, const vector<T> & n){

	for (typename vector<T>::const_iterator it = n.begin(); it != n.end(); ++it)
		ostr << *it << ' ';
	//ostr << '\n';
	return ostr;
};

// 
/**
 *
 */
template <class T=double>
class Kernel : public vector<T> {

public:

	inline
	void resize(size_t s){
		vector<T>::resize(s);
		dimension = static_cast<double>(s);
		sigma2 = 1.0;
	}

	// dimension
	double dimension;

	// deviation
	double sigma2;

	inline
	double distance(const vector<T> & v){
		double result = 0.0;
		double d;
		typename vector<T>::const_iterator it  =  vector<T>::begin();
		typename vector<T>::const_iterator vit = v.begin();
		while (it !=  vector<T>::end()){
			d = (*it-*vit);
			result += d*d;
			++it;
			++vit;
		}
		return 1.0/sqrt(2*M_PI*sigma2)*exp(-result/(2.0*sigma2));
	}

	double prior;

	void train(const vectorData & data){

		vector<T> sum(this->size());
		vector<T> sum2(this->size());
		double d;

		for (vectorData::const_iterator it=data.begin(); it!=data.end(); ++it ) {

			d = this->distance(*it);

			cout << *it << ", distance:\t " << d << endl;

			typename vector<T>::const_iterator vit=it->begin();
			typename vector<T>::iterator sit=sum.begin();
			typename vector<T>::iterator sit2=sum2.begin();

			while (vit!=it->end()) {
				*sit += *vit;
				*sit2 += (*vit)*(*vit);
				++vit;
				++sit;
				++sit2;
			}

		}


		typename vector<T>::iterator it=this->begin();
		typename vector<T>::iterator sit=sum.begin();
		typename vector<T>::iterator sit2=sum2.begin();

		const double coeff = 0.25;
		const double coeff2 = 1-coeff;
		const double n = static_cast<double>(data.size());

		while (it != this->end()) {
			*it = coeff2*(*it) + coeff*(*sit)/n;
			//*sit += *vit;
			//*sit2 += (*vit)*(*vit);
			++it;
			++sit;
			++sit2;
		}

	}



};

template <class T>
ostream & operator<<(ostream & ostr, const Kernel<T> & n){
	//ostr << "Kernel n" << n.size() << '\n';

	for (typename vector<T>::const_iterator it = n.begin();
			it != n.end();
			++it){
		ostr << *it << ' ';
	}
	ostr << ' ' << '[' << n.dimension << "], sigma2=" << n.sigma2;
	return ostr;
}


} // drain

using namespace drain;


typedef set<Kernel<double> > kernelSet;

void readVectors(int argc, char **argv, vectorData & data){

	Variable variable;
	variable.setType(typeid(double));
	static vectorD v;

	for (int l = 1; l < argc; ++l) {
		variable = (const char *)argv[l];
		// variable.info();
		cerr << variable << '\n';
		variable.toSequence(v);
		data.push_back(v);
	}

	cerr << "Read input vectors, N=" << argc << endl;

}

int main(int argc, char **argv){



	Kernel<double> k;
	k.resize(3);
	k[0] = 0.1;
	k[0] = 0.2;
	k[0] = 0.3;
	//k.update();


	cout << k << endl;

	vectorData data;

	readVectors(argc, argv, data);

	k.train(data);

	cout << k << endl;

	/*
  for (vectorData::const_iterator it=data.begin(); it!=data.end(); ++it ) {
    cout << *it << endl;
  }
	 */

	return 0;
}

