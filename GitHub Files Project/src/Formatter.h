// Formatter.h
// Member: Roger Fady Safwat - 2501381

#ifndef FORMATTER_H
#define FORMATTER_H

#include "Matrix.h"
#include <string>

string formatReal(float value);
string formatComplex(complex<float> value);
string formatMatrix(const Matrix& a);

#endif
