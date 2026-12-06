/** @file Matrix.cpp
	@brief		Matrix class file
	@author		Colombe M'boungou
	@date		January 2020
 */

#include "Matrix.h"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstring>
#include <iostream>
#include <utility>

using namespace std;

/**
* @brief	get the index an element in a matrix
*
* @param[in]	i	int	The row index
* @param[in]	j	int The column index
* @return	size_t	The index of the element at row i ; column j
*/
size_t Matrix::index(int i, int j) const
{
	assert(i >= 0 && i < this->Rows && j >= 0 && j < this->Cols);
	return (size_t)j + (size_t)this->Cols * (size_t)i;
}

/*0 1 2 3
4 5 6 7
8 9 10 11*/

/**
* @brief	initialize an empty 0 x 0 matrix
*/
Matrix::Matrix() : Rows(0), Cols(0), Array(nullptr)
{
}

/**
* @brief	initialize a uniform zero matrix
*
* @param[in]		rows int	The number of rows
* @param[in]		cols int	The number of columns
*/
Matrix::Matrix(int rows, int cols) : Matrix(rows, cols, 0.0)
{
}

/**
* @brief	initialize a uniform matrix
*
* @param[in]	rows	The number of rows
* @param[in]	cols	The number of columns
* @param[in]	value	The value of all the elements
*/
Matrix::Matrix(int rows, int cols, double value)
{
	assert(rows >= 0 && cols >= 0);
	this->Array = new double[(size_t)rows * cols];
	this->Rows = rows;
	this->Cols = cols;

	double* p_element = this->Array;
	for (size_t i = 0; i < (size_t)rows * cols; i++)
	{
		*p_element++ = value;
	}
}

/**
* @brief	copy constructor : the elements are copied into a new buffer
*
* @param[in]	other	The matrix to copy
*/
Matrix::Matrix(const Matrix& other) : Matrix(other.Rows, other.Cols)
{
	memcpy(this->Array, other.Array, sizeof(double) * (size_t)Rows * Cols);
}

/**
* @brief	move constructor : takes over the buffer of other, which becomes 0 x 0
*
* @param[in,out]	other	The matrix to move from
*/
Matrix::Matrix(Matrix&& other) noexcept : Rows(other.Rows), Cols(other.Cols), Array(other.Array)
{
	other.Rows = 0;
	other.Cols = 0;
	other.Array = nullptr;
}

/**
* @brief	assignment (copy-and-swap) : other is a copy, or the moved matrix
*
* @param[in]	other	The matrix to assign
* @return	Matrix&		This matrix
*/
Matrix& Matrix::operator=(Matrix other)
{
	swap(this->Rows, other.Rows);
	swap(this->Cols, other.Cols);
	swap(this->Array, other.Array);
	return *this;
}

/**
* @brief	matrix destructor, releases the buffer
*/
Matrix::~Matrix()
{
	delete[] this->Array;
}

/**
* @brief	release the buffer before the end of scope, the matrix becomes 0 x 0
*			calling it is optional and safe: the destructor will not free twice
*/
void Matrix::free(void)
{
	delete[] this->Array;
	this->Array = nullptr;
	this->Rows = 0;
	this->Cols = 0;
}

/**
*	@brief	initialize an identity matrix
*
*	@param[in]	rows	The number of rows
*	@param[in]	cols	The number of columns
*	@return	Matrix		The initialized matrix
*/
Matrix Matrix::Identity(int rows, int cols)
{
	Matrix identity = Matrix(rows, cols);

	for (int i = 0; i < min(rows, cols); i++)
	{
		identity.set(i, i, 1);
	}

	return identity;
}


/**
* @brief	get the number of rows in a matrix
*
* @return	The  number of rows
*/
int Matrix::getRows(void) const
{
	return this->Rows;
}



/**
* @brief	get the number of columns in a matrix
*
* @return	The  number of columns
*/
int Matrix::getCols(void) const
{
	return this->Cols;
}



/**
* @brief	get the array pointer of a matrix
*
* @return	double*		The array pointer
*/
double* Matrix::getArray(void)
{
	return this->Array;
}


/**
* @brief	get the pointer to the element at row i , column j of a matrix
*
* @param[in]	i	The row index
* @param[in]	j	The column index
* @return	double*	The pointer to the element at row i , column j
*/
double* Matrix::pointer(int i, int j)
{
	return this->Array + this->index(i, j);
}

/**
* @brief	get the pointer to the element at row i , column j of a const matrix
*
* @param[in]	i	The row index
* @param[in]	j	The column index
* @return	const double*	The pointer to the element at row i , column j
*/
const double* Matrix::pointer(int i, int j) const
{
	return this->Array + this->index(i, j);
}

/**
* @brief	get the element at row i , column j of a matrix
*
* @param[in]	i	The row index
* @param[in]	j	The column index
* @return	double	The element at row i , column j
*/
double Matrix::element(int i, int j) const
{
	return *this->pointer(i, j);
}

/**
* @brief	set the element at row i , column j of a matrix
*
* @param[in]	i	The row index
* @param[in]	j	The column index
* @param[in]	x	The new value
*/
void Matrix::set(int i, int j, double x)
{
	*this->pointer(i, j) = x;
}



/**
 * @brief	add two matrices together
 *
 * @param[in]	b	The other matrix to add with
 * @return		Matrix		The result of the addition, or a 0 x 0 matrix if the sizes differ
 */

Matrix  Matrix::operator+(const Matrix& b) const
{
	int rows = this->getRows();
	int cols = this->getCols();

	if ((rows != b.getRows()) || (cols != b.getCols()))
	{
		return  Matrix(0, 0);
	}

	Matrix m = Matrix(rows, cols);
	double* p_m = m.Array;
	const double* p_a = this->Array;
	const double* p_b = b.Array;

	for (size_t i = 0; i < (size_t)rows * cols; i++)
	{
		*p_m++ = *p_a++ + *p_b++;
	}
	return m;
}

/**
 * @brief	substract two matrices
 *
 * @param[in]	b	The matrix to substract
 * @return		Matrix		The result of the substraction, or a 0 x 0 matrix if the sizes differ
 */

Matrix  Matrix::operator-(const Matrix& b) const
{
	int rows = this->getRows();
	int cols = this->getCols();

	if ((rows != b.getRows()) || (cols != b.getCols()))
	{
		return  Matrix(0, 0);
	}

	Matrix m = Matrix(rows, cols);
	double* p_m = m.Array;
	const double* p_a = this->Array;
	const double* p_b = b.Array;

	for (size_t i = 0; i < (size_t)rows * cols; i++)
	{
		*p_m++ = *p_a++ - *p_b++;
	}
	return m;
}

/**
 * @brief	multiply two matrices together (naive algorithm)
 *
 * @param[in]	b	The other matrix to multiply with
 * @return			Matrix		The result of the multiplication, or a 0 x 0 matrix if the sizes are incompatible
 */

Matrix  Matrix::operator*(const Matrix& b) const
{
	int rows = this->getRows();
	int cols = b.getCols();
	int inner = this->getCols();

	if (inner != b.getRows())
	{
		return  Matrix(0, 0);
	}

	Matrix m = Matrix(rows, cols);

	// i-k-j order : the inner loop walks both b and m row by row (cache friendly)
	for (int i = 0; i < rows; i++)
	{
		double* p_m_row = m.pointer(i, 0);
		for (int k = 0; k < inner; k++)
		{
			double a_ik = this->element(i, k);
			const double* p_b_row = b.Array + (size_t)k * cols;
			for (int j = 0; j < cols; j++)
			{
				p_m_row[j] += a_ik * p_b_row[j];
			}
		}
	}
	return m;
}

/**
 * @brief	exact equality test
 *
 * @param[in]	b	The other matrix
 * @return		bool	true if both matrices have the same size and the same elements
 */
bool Matrix::operator==(const Matrix& b) const
{
	if (this->getRows() != b.getRows() || this->getCols() != b.getCols())
	{
		return false;
	}
	for (size_t i = 0; i < (size_t)Rows * Cols; i++)
	{
		if (this->Array[i] != b.Array[i])
		{
			return false;
		}
	}
	return true;
}

/**
 * @brief	exact inequality test
 *
 * @param[in]	b	The other matrix
 * @return		bool	negation of operator==
 */
bool Matrix::operator!=(const Matrix& b) const
{
	return !(this->operator==(b));
}

/**
 * @brief	approximate equality test, robust to floating point rounding
 *
 * Elements x and y are considered equal when |x - y| <= tolerance * max(1, |x|, |y|).
 * Use it to compare results of different algorithms (e.g. Strassen vs naive product).
 *
 * @param[in]	b			The other matrix
 * @param[in]	tolerance	The relative tolerance
 * @return		bool		true if both matrices have the same size and close elements
 */
bool Matrix::isClose(const Matrix& b, double tolerance) const
{
	if (this->getRows() != b.getRows() || this->getCols() != b.getCols())
	{
		return false;
	}
	for (size_t i = 0; i < (size_t)Rows * Cols; i++)
	{
		double x = this->Array[i];
		double y = b.Array[i];
		double scale = max(1.0, max(fabs(x), fabs(y)));
		if (fabs(x - y) > tolerance * scale)
		{
			return false;
		}
	}
	return true;
}

/**
 * @brief	operator multiply a matrix with a scalar
 *
 * @param[in]	scalar	The scalar to multiply the matrix with
 * @return		Matrix			The result
 */
Matrix  Matrix::operator*(double  scalar) const
{
	return this->multiply(scalar);
}

/**
 * @brief	multiply a matrix with a scalar
 *
 * @param[in]	scalar	The scalar to multiply the matrix with
 * @return		Matrix			The result
 */
Matrix Matrix::multiply(double scalar) const
{
	int rows = this->Rows;
	int  cols = this->Cols;
	Matrix M = Matrix(rows, cols);

	const double* a_element = this->Array;
	double* m_element = M.Array;
	for (size_t i = 0; i < (size_t)rows * cols; i++)
	{
		*m_element++ = scalar * *a_element++;
	}
	return M;
}

/**
 * @brief	naive matrix product c = a * b
 *
 * @param[in]	a	The left matrix
 * @param[in]	b	The right matrix
 * @param[out]	c	The result, resized as needed
 */
void Matrix::multiply(const Matrix& a, const Matrix& b, Matrix& c)
{
	c = a * b;
}

/**
 * @brief	print the elements of the matrix row after row, tab separated
 *
 * @param[in,out]	out	The output stream
 * @param[in]		m	The matrix to print
 * @return			ostream&	The output stream
 */
ostream& operator <<(ostream& out, const Matrix& m)
{
	for (int i = 0; i < m.Rows; i++)
	{
		for (int j = 0; j < m.Cols; j++)
		{
			out << m.element(i, j) << "\t";
		}
		out << endl;
	}
	return out;
}

/**
 * @brief	display the size and the elements of the matrix row after row
 */
void Matrix::display(void) const
{
	cout << this->Rows << " rows x " << this->Cols << " columns" << endl;
	cout << *this << endl;
}

/**
 * @brief	copy a block of this matrix into another matrix
 *
 * @param[out]	dst	The destination matrix, at least (i2 - i1 + 1) x (j2 - j1 + 1)
 * @param[in]	i1	The first row
 * @param[in]	i2	The last row (included)
 * @param[in]	j1	The first column
 * @param[in]	j2	The last column (included)
 */
void Matrix::submatrix(Matrix &dst, int i1, int i2, int j1, int j2) const
{
	int rows = i2 - i1 + 1;
	int cols = j2 - j1 + 1;
	assert(rows <= dst.Rows && cols <= dst.Cols);

	// number of bytes to copy each row
	size_t num_bytes = sizeof(double) * cols;

	// copy each sub-rows from the source matrix
	for (int i = 0; i < rows; i++)
	{
		memcpy(dst.pointer(i, 0), this->pointer(i + i1, j1), num_bytes);
	}
}

/**
 * @brief	fill the top-left n x m block with 0, 1, 2, ... row after row (handy for tests)
 *
 * @param[in]	n	The number of rows to fill
 * @param[in]	m	The number of columns to fill
 */
void Matrix::testMatrix(int n, int m)
{
	int k = 0;
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < m; j++)
		{
			this->set(i, j, k);
			k += 1;
		}
	}
}

/**
 * @brief	split this matrix into 4 quadrants
 *
 * q1 | q2
 * --------
 * q3 | q4
 *
 * @param[out]	a	The top-left quadrant
 * @param[out]	b	The top-right quadrant
 * @param[out]	c	The bottom-left quadrant
 * @param[out]	d	The bottom-right quadrant
 */
void Matrix::divide(Matrix &a, Matrix &b, Matrix &c, Matrix &d) const
{
	int n = this->getRows();
	int m = this->getCols();

	int n_2 = n / 2;
	int m_2 = m / 2;

	this->submatrix(a, 0, n_2-1, 0, m_2-1);
	this->submatrix(b, 0, n_2-1, m_2, m-1);
	this->submatrix(c, n_2, n-1, 0, m_2-1);
	this->submatrix(d, n_2, n-1, m_2, m-1);
}

/**
 * @brief	assemble 4 quadrants of equal size into this matrix (inverse of divide)
 *
 * @param[in]	q1	The top-left quadrant
 * @param[in]	q2	The top-right quadrant
 * @param[in]	q3	The bottom-left quadrant
 * @param[in]	q4	The bottom-right quadrant
 */
void Matrix::concatenate(const Matrix& q1, const Matrix& q2, const Matrix& q3, const Matrix& q4)
{
	int n_2 = q1.getRows();
	int m_2 = q1.getCols();
	assert(this->Rows == 2 * n_2 && this->Cols == 2 * m_2);

	// number of bytes to copy each row
	size_t num_bytes = sizeof(double) * m_2;

	for (int i = 0; i < n_2; i++)
	{
		memcpy(this->pointer(i, 0), q1.pointer(i, 0), num_bytes);
		memcpy(this->pointer(i, m_2), q2.pointer(i, 0), num_bytes);
		memcpy(this->pointer(i + n_2, 0), q3.pointer(i, 0), num_bytes);
		memcpy(this->pointer(i + n_2, m_2), q4.pointer(i, 0), num_bytes);
	}
}

/**
 * @brief	matrix product c = a * b using Strassen's algorithm (7 recursive products instead of 8)
 *
 * Square matrices larger than STRASSEN_THRESHOLD are split into quadrants; odd sizes are
 * padded with a zero row and column. Smaller or non-square matrices use the naive product.
 *
 * @param[in]	A	The left matrix
 * @param[in]	B	The right matrix
 * @param[out]	C	The result, resized as needed (may be the same object as A or B)
 */
void Matrix::StrassenMultiply(const Matrix &A , const Matrix& B, Matrix &C)
{
	// check size
	if (A.getCols() != B.getRows())
	{
		cerr << "incompatible sizes" << endl;
		C = Matrix(0, 0);
		return;
	}

	int n = A.getRows();

	// deal with base case
	if (n <= STRASSEN_THRESHOLD || n != A.getCols() || n != B.getCols())
	{
		multiply(A, B, C);
		return;
	}

	if (n % 2 != 0)
	{
		// pad with a zero row and column so the matrices split into equal quadrants
		Matrix A_pad = Matrix(n + 1, n + 1);
		Matrix B_pad = Matrix(n + 1, n + 1);
		for (int i = 0; i < n; i++)
		{
			memcpy(A_pad.pointer(i, 0), A.pointer(i, 0), sizeof(double) * n);
			memcpy(B_pad.pointer(i, 0), B.pointer(i, 0), sizeof(double) * n);
		}
		Matrix C_pad;
		StrassenMultiply(A_pad, B_pad, C_pad);

		Matrix result = Matrix(n, n);
		C_pad.submatrix(result, 0, n - 1, 0, n - 1);
		C = move(result);
		return;
	}

	int n_2 = n / 2;

	// divide into 4 quadrants
	//	A = | a b |		B = | e f |
	//		| c d |			| g h |
	Matrix a = Matrix(n_2, n_2);
	Matrix b = Matrix(n_2, n_2);
	Matrix c = Matrix(n_2, n_2);
	Matrix d = Matrix(n_2, n_2);

	A.divide(a, b, c, d);

	Matrix e = Matrix(n_2, n_2);
	Matrix f = Matrix(n_2, n_2);
	Matrix g = Matrix(n_2, n_2);
	Matrix h = Matrix(n_2, n_2);

	B.divide(e, f, g, h);

	// conquer : the matrix product is not commutative, operands must stay in this order
	Matrix p1, p2, p3, p4, p5, p6, p7;

	StrassenMultiply(a, f - h, p1);			// p1 = a (f - h)
	StrassenMultiply(a + b, h, p2);			// p2 = (a + b) h
	StrassenMultiply(c + d, e, p3);			// p3 = (c + d) e
	StrassenMultiply(d, g - e, p4);			// p4 = d (g - e)
	StrassenMultiply(a + d, e + h, p5);		// p5 = (a + d)(e + h)
	StrassenMultiply(b - d, g + h, p6);		// p6 = (b - d)(g + h)
	StrassenMultiply(a - c, e + f, p7);		// p7 = (a - c)(e + f)

	// delete unnecessary matrices to save space
	a.free(); b.free(); c.free(); d.free();
	e.free(); f.free(); g.free(); h.free();

	// recombine
	Matrix q1 = p5 + p4 - p2 + p6;
	Matrix q2 = p1 + p2;
	Matrix q3 = p3 + p4;
	Matrix q4 = p1 + p5 - p3 - p7;

	Matrix result = Matrix(n, n);
	result.concatenate(q1, q2, q3, q4);
	C = move(result);
}
