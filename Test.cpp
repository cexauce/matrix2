/** @file Test.cpp
	@brief		code to test matrix class : basic operations and correctness checks
	@author		Colombe M'boungou
	@date		January 2020
 */

#include "Matrix.h"
#include <cstdlib>
#include <iostream>
#include <string>

using namespace std;

static int failures = 0;

/** print the result of a check and count failures */
static void check(const char* name, bool ok)
{
	cout << (ok ? "[ OK ] " : "[FAIL] ") << name << endl;
	if (!ok)
	{
		failures++;
	}
}

/** random matrix with integer elements in [0, 9] */
static Matrix randomMatrix(int rows, int cols)
{
	Matrix m = Matrix(rows, cols);
	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < cols; j++)
		{
			m.set(i, j, rand() % 10);
		}
	}
	return m;
}

int main()
{
	cout << "start" << endl;

	Matrix ones = Matrix(4, 3, 1);
	cout << "m\t";
	ones.display();

	Matrix i = Matrix::Identity(3, 4) * 5.0;
	cout << "i\t";
	i.display();

	Matrix s = ones * i;
	cout << "m * i\t";
	s.display();

	// non-square product : (4 x 3) * (3 x 4) = 4 x 4 with 5 on the first 3 columns
	Matrix expected = Matrix(4, 4);
	for (int r = 0; r < 4; r++)
	{
		for (int c = 0; c < 3; c++)
		{
			expected.set(r, c, 5);
		}
	}
	check("non-square product", s == expected);

	Matrix a = randomMatrix(5, 5);
	Matrix b = randomMatrix(5, 5);
	check("a + b - b == a", (a + b) - b == a);
	check("a * I == a", a * Matrix::Identity(5, 5) == a);
	check("incompatible sizes give 0 x 0", (ones * ones).getRows() == 0);

	// copies are deep
	Matrix copy = a;
	copy.set(0, 0, 100);
	check("copy is independent", a.element(0, 0) != 100);

	// Strassen against the naive product, on sizes above the threshold
	int sizes[] = { 512, 300, 301 };
	for (int n : sizes)
	{
		Matrix x = randomMatrix(n, n);
		Matrix y = randomMatrix(n, n);
		Matrix strassen;
		Matrix::StrassenMultiply(x, y, strassen);
		string name = "strassen == naive, n = " + to_string(n);
		check(name.c_str(), strassen.isClose(x * y));
	}

	cout << (failures == 0 ? "all tests passed" : "some tests FAILED") << endl;
	cout << "end" << endl;
	return failures == 0 ? 0 : 1;
}
