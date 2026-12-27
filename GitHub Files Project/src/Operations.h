// Operations.h
// Member: Rzan Mohamed Sayed Ahmed - 2501262
// + - * ^ T
// All of them return false if there is an error.

#ifndef OPERATIONS_H
#define OPERATIONS_H

#include "Matrix.h"

bool add(const Matrix& a, const Matrix& b, Matrix& result);
bool subtract(const Matrix& a, const Matrix& b, Matrix& result);
bool multiply(const Matrix& a, const Matrix& b, Matrix& result);
bool power(const Matrix& a, int exponent, Matrix& result);

// multiply in double, used in power and divide too (check the sizes first)
Table multiplyTables(const Table& a, const Table& b);

Matrix transpose(const Matrix& a);

#endif
