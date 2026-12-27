// Parser.h
// Member: Martin Osama Nasif - 2501330
// All functions return false if the text is wrong.

#ifndef PARSER_H
#define PARSER_H

#include "Matrix.h"
#include <string>

// 5, -2.5, +3, .5
bool parseReal(const string& text, double& value);

// 5, 1+2i, 1-2j, 2i+1, i, -j, 4i, (1,2)
bool parseComplex(const string& text, complex<double>& value);

// [1 2;3 4]
bool parseMatrix(const string& text, Matrix& result);

#endif
