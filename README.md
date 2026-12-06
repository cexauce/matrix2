# matrix2

A small C++ library for dense matrices of `double`, with a matrix product based on
[Strassen's algorithm](https://en.wikipedia.org/wiki/Strassen_algorithm).

## Features

- Operators: `+`, `-`, `*` (matrix and scalar), `==`, `!=`, and `<<` to print to a stream
- `isClose()` compares matrices up to a floating point tolerance
- `Matrix::Identity(rows, cols)`, uniform and zero matrices
- Element access: `element(i, j)`, `set(i, j, x)`, `pointer(i, j)`
- Block operations: `submatrix()`, `divide()` into quadrants, `concatenate()` quadrants
- `Matrix::StrassenMultiply(a, b, c)`: matrix product with subcubic complexity, O(n^2.81)

## Usage

```cpp
#include "Matrix.h"
#include <iostream>

int main()
{
	Matrix a = Matrix(3, 3, 1.0);			// 3 x 3 matrix filled with 1
	Matrix i = Matrix::Identity(3, 3);

	Matrix b = (a + i) * 2.0;
	Matrix c = a * b;						// naive product
	std::cout << c;

	Matrix d;
	Matrix::StrassenMultiply(a, b, d);		// same result, using Strassen's algorithm
	std::cout << d.isClose(c) << std::endl;	// 1
}
```

Compile it together with `Matrix.cpp`:

```sh
g++ -std=c++11 -O2 main.cpp Matrix.cpp -o main
```

`Test.cpp` and `Test2.cpp` contain more examples.

## Build, test and benchmark

```sh
make            # builds ./test and ./benchmark
make check      # runs the tests
./benchmark 2048    # times Strassen against the naive product on 2048 x 2048 matrices
make docs       # generates the HTML documentation in docs/html (needs doxygen)
```

Sample run on 2048 x 2048 matrices: Strassen 1.8 s, naive 4.4 s.

## Implementation

- Elements are stored row after row in a single 1D buffer owned by the matrix. Copies are
  deep and the buffer is released by the destructor. `free()` releases it earlier if needed.
- Strassen's algorithm splits square matrices into 4 quadrants and computes 7 recursive
  products instead of 8. Odd sizes are padded with a zero row and column. Below
  `Matrix::STRASSEN_THRESHOLD` (256), and for non-square matrices, it uses the naive product,
  which is faster on small matrices.
- Size mismatches in `+`, `-` and `*` return a 0 x 0 matrix.
- Indices are checked with `assert` in debug builds; compile with `-DNDEBUG` to remove the checks.

## Documentation

The API is documented with Doxygen comments. Run `make docs` (or `doxygen Doxyfile`) and open
`docs/html/index.html`.

## Roadmap

- Multithreaded matrix product
- Determinant, inverse, trace
- Diagonal and random matrices, `isDiagonal()`, `isSymmetric()`
- Template class for other element types (`int`, `float`, ...)
