/** @file Matrix.h
	@brief		Matrix class header file
	@author		Colombe M'boungou
	@date		January 2020
 */
#pragma once
#include <cstddef>
#include <iostream>

/** A matrix class
 *  This class implements a dense matrix of doubles and its operations.
 *  Elements are stored row after row in a single 1D buffer that the matrix owns:
 *  copies are deep and the memory is released by the destructor.
 */
class Matrix
{
public:

	/** Below this size, StrassenMultiply() falls back to the naive product (faster on small matrices) */
	static const int STRASSEN_THRESHOLD = 256;

	Matrix();									/**<	 initialize an empty 0 x 0 matrix */
	Matrix(int rows, int cols);					/**<	 initialize zero matrix rows * cols */
	Matrix(int rows, int cols, double value);	/**<	 initialize matrix with all elements equal to value */
	Matrix(const Matrix& other);				/**<	 deep copy */
	Matrix(Matrix&& other) noexcept;			/**<	 move: takes over the buffer of other */
	Matrix& operator=(Matrix other);			/**<	 copy / move assignment */

	~Matrix();									/**<	destructor, releases the buffer */
	void free(void);							/**<	release the buffer early; the matrix becomes 0 x 0 */

	Matrix operator+(const Matrix& b) const;		/**<	Matrix addition  ; example :	M = A + B */
	Matrix operator-(const Matrix& b) const;		/**<	Matrix substraction  ; example :	M = A - B */
	Matrix operator*(const Matrix& b) const;		/**<	Matrix multiply  ; example :	M = A * B */
	Matrix operator*(double scalar) const;		/**<	Matrix multiply by scalar		M = B * scalar */
	bool operator==(const Matrix& b) const;		/**<	true if both matrices have the same size and exactly the same elements */
	bool operator!=(const Matrix& b) const;		/**<	negation of operator== */
	bool isClose(const Matrix& b, double tolerance = 1e-9) const;	/**<	equality up to a relative tolerance */
	friend std::ostream& operator<<(std::ostream& stream, const Matrix& m);	/**<	print the matrix ; example : cout << M */

	static void StrassenMultiply(const Matrix& a, const Matrix& b, Matrix& c);	/**<	c = a * b using Strassen's algorithm */
	static void multiply(const Matrix& a, const Matrix& b, Matrix& c);			/**<	c = a * b using the naive algorithm */
	static Matrix Identity(int rows, int cols);	/**<	initialize the identity matrix */

	Matrix multiply(double scalar) const;		/**<	multiply a matrix by a scalar */

	void divide(Matrix& q1, Matrix& q2, Matrix& q3, Matrix& q4) const;		/**<	split an even-sized matrix into its 4 quadrants */
	void concatenate(const Matrix& q1, const Matrix& q2, const Matrix& q3, const Matrix& q4);	/**<	assemble 4 quadrants into this matrix */
	void submatrix(Matrix& M, int i1, int i2, int j1, int j2) const;		/**<	copy rows i1..i2, columns j1..j2 into M */

	int getRows(void) const;					/**<	get the number of rows a matrix */
	int getCols(void) const;					/**<	get the number of columns a matrix */
	double* getArray(void);						/**<	get the array pointer a matrix */
	void display(void) const;					/**<	display all elements row after row */
	size_t index(int i, int j) const;			/**<	return the index of an element at row i , column j */
	double* pointer(int i, int j);				/**<	return the pointer to the element at row i , column j */
	const double* pointer(int i, int j) const;	/**<	return the pointer to the element at row i , column j */
	double  element(int i, int j) const;		/**<	return the element at row i , column j */
	void set(int i, int j, double x);			/**<	set the element at row i , column j to x */
	void testMatrix(int n, int m);				/**<	fill the top-left n x m block with 0, 1, 2, ... row after row */

private:

	/**	number of rows*/
	int Rows;
	/**	number of columns*/
	int Cols;
	/** matrix is stored as 1D double array pointer */
	double* Array;
};
