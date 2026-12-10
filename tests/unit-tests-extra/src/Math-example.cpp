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
  REQUIRE:
  // g++ -I. drain/examples/Math-example.cpp -o Math-example
 */
#include <cmath>
#include <cstring>
#include <iostream>
#include <stdlib.h>

#include <drain/Log.h>
#include <drain/util/Math.h>
#include <drain/util/Test.h>

using namespace drain;

static
bool close(double x, double y, double tolerance = 1e-9){
	return std::fabs(x - y) < tolerance;
}

/// True, if the matrix equals the identity matrix (within tolerance)
static
bool isIdentity(const Matrix<double> & m){
	for (size_t i = 0; i < m.getRows(); ++i){
		for (size_t j = 0; j < m.getColumns(); ++j){
			if (!close(m(i,j), (i==j) ? 1.0 : 0.0)){
				return false;
			}
		}
	}
	return true;
}

/// Checks matrix and vector operations
void run_tests(){

	{
		Matrix<double> A(3,2);
		DRAIN_TEST("matrix: rows", expectEqual, A.getRows(), 3);
		DRAIN_TEST("matrix: columns", expectEqual, A.getColumns(), 2);
		A(2,1) = 4.5;
		DRAIN_TEST("matrix: element access", expectEqual, A(2,1), 4.5);
		const Matrix<double> & constA = A;
		DRAIN_TEST("matrix: const element access", expectEqual, constA(2,1), 4.5);
	}

	// Inverse of a known matrix, and A*inv(A) = I
	{
		Matrix<double> A(3,3);
		const double values[3][3] = {{1,2,3},{0,1,4},{5,6,0}};
		for (size_t i = 0; i < 3; ++i)
			for (size_t j = 0; j < 3; ++j)
				A(i,j) = values[i][j];

		Matrix<double> B;
		A.inverse(B);
		DRAIN_TEST("inverse: rows", expectEqual, B.getRows(), 3);
		DRAIN_TEST("inverse: columns", expectEqual, B.getColumns(), 3);

		Matrix<double> C;
		A.multiply(B, C);
		DRAIN_TEST("inverse: A*inv(A) is identity", expectTrue, isIdentity(C));
		B.multiply(A, C);
		DRAIN_TEST("inverse: inv(A)*A is identity", expectTrue, isIdentity(C));

		// Inverse of an inverse
		Matrix<double> D;
		B.inverse(D);
		DRAIN_TEST("inverse: inv(inv(A)) = A, (0,2)", expectTrue, close(D(0,2), 3.0));
		DRAIN_TEST("inverse: inv(inv(A)) = A, (2,0)", expectTrue, close(D(2,0), 5.0));
	}

	// Diagonal matrix
	{
		Matrix<double> A(3,3);
		A(0,0) = 2.0;
		A(1,1) = 4.0;
		A(2,2) = 5.0;
		Matrix<double> B;
		A.inverse(B);
		DRAIN_TEST("diagonal inverse (0,0)", expectTrue, close(B(0,0), 0.5));
		DRAIN_TEST("diagonal inverse (1,1)", expectTrue, close(B(1,1), 0.25));
		DRAIN_TEST("diagonal inverse (2,2)", expectTrue, close(B(2,2), 0.2));
		DRAIN_TEST("diagonal inverse (0,1)", expectTrue, close(B(0,1), 0.0));
	}

	// Vectors
	{
		Vector<double> v(3);
		v(0) = 1.0;
		v(1) = 2.0;
		v(2) = 4.0;
		Vector<double> w(3, false);
		w(0) = 10.0;
		w(1) = 20.0;
		w(2) = 30.0;

		Matrix<double> C;
		w.multiply(v, C);
		DRAIN_TEST("dot product: size", expectEqual, C.getRows() * C.getColumns(), 1);
		DRAIN_TEST("dot product: value", expectTrue, close(C(0,0), 10.0 + 40.0 + 120.0));

		v.multiply(w, C);
		DRAIN_TEST("outer product: rows", expectEqual, C.getRows(), 3);
		DRAIN_TEST("outer product: columns", expectEqual, C.getColumns(), 3);
		DRAIN_TEST("outer product: (0,0)", expectTrue, close(C(0,0), 10.0));
		DRAIN_TEST("outer product: (2,2)", expectTrue, close(C(2,2), 120.0));
		DRAIN_TEST("outer product: (1,2)", expectTrue, close(C(1,2), 60.0));
		DRAIN_TEST("outer product: (2,1)", expectTrue, close(C(2,1), 80.0));

		// Matrix times vector
		Matrix<double> I(3,3);
		I(0,0) = I(1,1) = I(2,2) = 1.0;
		I.multiply(v, C);
		DRAIN_TEST("identity*v: (0)", expectTrue, close(C(0,0), 1.0));
		DRAIN_TEST("identity*v: (2)", expectTrue, close(C(2,0), 4.0));
	}
}

int main(int argc, char **argv){

	if ((argc == 2) && (strcmp(argv[1], "test") == 0)){
		drain::getLog().setVerbosity(LOG_INFO);
		run_tests();
		return 0;
	}

	std::cout << "Matrix and vector demo (random 3x3 matrix, its inverse and products). Run '" << argv[0] << " test' for tests.\n\n";

	Matrix<double> A(3,3);
	for (size_t i = 0; i < A.getRows(); ++i)
		for (size_t j = 0; j < A.getColumns(); ++j)
			A(i,j) = drand48();
	std::cout << "A=" << A << '\n';

	Matrix<double> B, C;
	A.inverse(B);
	std::cout << "B=inv(A)=" << B << '\n';
	A.multiply(B, C);
	std::cout << "A*B=" << C << '\n';

	return 0;
}
