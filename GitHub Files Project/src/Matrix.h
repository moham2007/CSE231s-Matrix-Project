// Matrix.h
// Member: Rzan Mohamed Sayed Ahmed - 2501262

#ifndef MATRIX_H
#define MATRIX_H

#include <complex>
#include <vector>
using namespace std;

const int MAX_SIZE = 100;

// double version of the matrix, we calculate with it and round at the end
typedef vector< vector< complex<double> > > Table;

class Matrix {
public:
    Matrix();
    Matrix(int newRows, int newCols);

    int getRows() const;
    int getCols() const;
    bool isSquare() const;

    complex<float> get(int r, int c) const;

    // false if the value is too big for float
    bool set(int r, int c, complex<double> value);

    Table toTable() const;
    bool fromTable(const Table& table);

private:
    int rows;
    int cols;
    vector< vector< complex<float> > > values;
};

bool fitsInFloat(complex<double> value);

#endif
