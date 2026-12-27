// Matrix.cpp
// Member: Rzan Mohamed Sayed Ahmed - 2501262

#include "Matrix.h"
#include <cfloat>
#include <cmath>

// empty matrix
Matrix::Matrix() {
    rows = 0;
    cols = 0;
}

// matrix of zeros
Matrix::Matrix(int newRows, int newCols) {
    rows = newRows;
    cols = newCols;
    vector< complex<float> > zeroRow(cols);
    for (int r = 0; r < rows; r++) {
        values.push_back(zeroRow);
    }
}

int Matrix::getRows() const {
    return rows;
}

int Matrix::getCols() const {
    return cols;
}

bool Matrix::isSquare() const {
    return rows == cols;
}

complex<float> Matrix::get(int r, int c) const {
    return values[r][c];
}

bool Matrix::set(int r, int c, complex<double> value) {
    if (!fitsInFloat(value)) {
        return false;
    }
    values[r][c] = complex<float>(value);
    return true;
}

Table Matrix::toTable() const {
    Table table;
    for (int r = 0; r < rows; r++) {
        vector< complex<double> > row;
        for (int c = 0; c < cols; c++) {
            row.push_back(values[r][c]);
        }
        table.push_back(row);
    }
    return table;
}

bool Matrix::fromTable(const Table& table) {
    *this = Matrix((int)table.size(), (int)table[0].size());
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (!set(r, c, table[r][c])) {
                return false;
            }
        }
    }
    return true;
}

bool fitsInFloat(complex<double> value) {
    // FLT_MAX is the biggest float, infinity and nan also give false here
    return fabs(value.real()) <= FLT_MAX && fabs(value.imag()) <= FLT_MAX;
}
