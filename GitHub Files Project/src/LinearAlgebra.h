// LinearAlgebra.h
// Member: Mohamed Mostafa Mohamed Abdrabou - 2501301
// D, I and /

#ifndef LINEARALGEBRA_H
#define LINEARALGEBRA_H

#include "Matrix.h"

bool determinant(const Matrix& a, complex<float>& result);
bool inverse(const Matrix& a, Matrix& result);

// a / b = a * inverse of b
bool divide(const Matrix& a, const Matrix& b, Matrix& result);

#endif
