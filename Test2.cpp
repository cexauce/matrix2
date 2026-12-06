/** @file Test2.cpp
	@brief		benchmark : Strassen's algorithm against the naive matrix product
	@author		Colombe M'boungou
	@date		January 2020
 */

#include "Matrix.h"
#include <chrono>
#include <cstdlib>
#include <iostream>

using namespace std;
using namespace std::chrono;


int main(int argc, char** argv)
{
	cout << "start" << endl;

	// matrix size, can be given on the command line
	int n = argc > 1 ? atoi(argv[1]) : 1024;

	Matrix m = Matrix(n, n);
	m.testMatrix(n, n);

	Matrix r = Matrix(n, n);
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			r.set(i, j, rand() % 10);
		}
	}

	Matrix prod;

	auto start = high_resolution_clock::now();
	Matrix::StrassenMultiply(m, r, prod);
	auto stop = high_resolution_clock::now();

	auto duration = duration_cast<milliseconds>(stop - start);
	cout << "strassen : " << duration.count() << " ms" << endl;


	start = high_resolution_clock::now();
	Matrix check_prod = m * r;
	stop = high_resolution_clock::now();
	duration = duration_cast<milliseconds>(stop - start);

	cout << "naive    : " << duration.count() << " ms" << endl;

	cout << "check " << prod.isClose(check_prod) << endl;

	cout << "end" << endl;
}
