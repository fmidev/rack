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
 * REQUIRE:
	# g++ -I. drain/examples/Neural-example.cpp  -o Neural-example
  */
#include <iostream>
#include <vector>
#include <list>
#include <cmath>
//#include "../util/Caster.h"

using namespace std;
//using namespace drain;

namespace drain {

template <class T=double>
class NeuralVector : public vector<T> {

};


/// Risk of conflicts?
template <class T>
//ostream & operator<<(ostream & ostr, const NeuralVector<T> & n){
ostream & operator<<(ostream & ostr, const vector<T> & n){

     for (typename vector<T>::const_iterator it = n.begin(); it != 
n.end(); ++it)
       ostr << *it << ' ';
     ostr << '\n';
     return ostr;
};

// Rename PerceptronNeuron
/**
 *
 */
template <class T=double>
class Neuron {

public:

   Neuron(const vector<T> & input, T & output) : input(input), 
output(output) {
       weight.resize(input.size());
   };

   Neuron(const Neuron & n) : input(n.input), output(n.output) {
       weight.resize(input.size());
   };

   const vector<T> & input;
   vector<T> weight;
   T & output;

   inline
   void forward(){
     output = 0.0;
     vector<double>::const_iterator wit = weight.begin();
     vector<double>::const_iterator  it = input.begin();
     while (it != input.end()){
       output += (*wit)*(*it);
       ++it;
       ++wit;
     }
     output = 1.0 / ( 1.0 + exp(-output));
   };

};

template <class T>
ostream & operator<<(ostream & ostr, const Neuron<T> & n){
   ostr << "Neuron n" << n.input.size() << ',' << n.weight.size() << '\n';

   for (typename vector<T>::const_iterator it = n.weight.begin();
        it != n.weight.end();
        ++it){
     //cout << *it << '*' << *wit << endl;
     cout << *it << ' ';
     //++wit;
   }
     return ostr;
}

template <class T = double>
class Layer : public list<Neuron<T> > {
public:

   Layer(const vector<T> &input, vector<T> &output){
     build(input, output);
   };

   void build(const vector<T> &input, vector<T> &output) {
     int i = 0;
     for (typename vector<T>::iterator it = output.begin(); it != 
output.end(); ++it){
       list<Neuron<T> >::push_back(Neuron<double>(input, *it));
       this->rbegin()->weight[i % input.size()] = -.001;
       //this->rbegin()->index = i;
       ++i;
     }
   };

   void computeForward() {

     for (typename list<Neuron<T> >::iterator it = this->begin(); it != 
this->end(); ++it){
	it->forward();
     }

   };

   void computeBackward(const vector<T> &targetOutput, vector<T> 
&inputError) {
     double e;
     for (typename list<Neuron<T> >::iterator it = this->begin(); it != 
this->end(); ++it){
	it->forward();
     }
   }

   //protected neuronIndex;


};

template <class T>
ostream & operator<<(ostream & ostr, const Layer<T> & n){
   ostr << "Layer\n"; // todo name
   for (typename Layer<T>::const_iterator it = n.begin(); it != n.end(); 
++it){
       ostr << *it << endl;
   }
   //ostr << '\n';
   return ostr;
};

} // drain

using namespace drain;

int main(int argc, char **argv){

   vector<double> input(3);
   vector<double> hidden(5);
   vector<double> output(2);

   input[0] = 123.0;
   input[1] = 456.0;
   input[2] = 789.0;

   Neuron<double> n(input, output[0]);
   cout << n;
   //return 1;

   Layer<double> layer1(input, hidden);
   //Layer<double> layer1;
   //layer1.push_back(Neuron<double>(input, output[0]));
   //layer.push_back(Neuron<double>(input, output[1]));

   Layer<double> layer2(hidden, output);
   //layer2.push_back(Neuron<double>(input, output[0]));
   //layer2.push_back(Neuron<double>(input, output[1]));

   layer1.computeForward();
   layer2.computeForward();

   cout << "Input:" << endl;
   cout << input << endl;
   cout << "Layer 1:" << endl;
   cout << layer1 << endl;
   cout << "Hidden" << endl;
   cout << hidden << endl;
   cout << "Layer 1:" << endl;
   cout << layer2 << endl;
   cout << "Output:" << endl;
   cout << output << endl;

   return 0;
}

