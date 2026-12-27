// Operations.cpp
// Member: Rzan Mohamed Sayed Ahmed - 2501262

#include "Operations.h"

bool add(const Matrix& a, const Matrix& b, Matrix& result) {
    if (a.getRows() != b.getRows() || a.getCols() != b.getCols()) {
        return false;
    }
    Matrix sum(a.getRows(), a.getCols());
    for (int r = 0; r < a.getRows(); r++) {
        for (int c = 0; c < a.getCols(); c++) {
            complex<double> x = a.get(r, c);
            complex<double> y = b.get(r, c);
            if (!sum.set(r, c, x + y)) {
                return false;
            }
        }
    }
    result = sum;
    return true;
}

bool subtract(const Matrix& a, const Matrix& b, Matrix& result) {
    if (a.getRows() != b.getRows() || a.getCols() != b.getCols()) {
        return false;
    }
    Matrix difference(a.getRows(), a.getCols());
    for (int r = 0; r < a.getRows(); r++) {
        for (int c = 0; c < a.getCols(); c++) {
            complex<double> x = a.get(r, c);
            complex<double> y = b.get(r, c);
            if (!difference.set(r, c, x - y)) {
                return false;
            }
        }
    }
    result = difference;
    return true;
}

Table multiplyTables(const Table& a, const Table& b) {
    int rows = (int)a.size();
    int inner = (int)b.size();   // = columns of a
    int cols = (int)b[0].size();

    Table product(rows, vector< complex<double> >(cols));
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            // row r of a * column c of b
            complex<double> sum = 0;
            for (int k = 0; k < inner; k++) {
                sum = sum + a[r][k] * b[k][c];
            }
            product[r][c] = sum;
        }
    }
    return product;
}

bool multiply(const Matrix& a, const Matrix& b, Matrix& result) {
    if (a.getCols() != b.getRows()) {
        return false;
    }
    return result.fromTable(multiplyTables(a.toTable(), b.toTable()));
}

// repeated squaring: A^13 = A^8 * A^4 * A
bool power(const Matrix& a, int exponent, Matrix& result) {
    if (!a.isSquare() || exponent < 1) {
        return false;
    }

    // identity matrix
    int n = a.getRows();
    Table answer(n, vector< complex<double> >(n));
    for (int i = 0; i < n; i++) {
        answer[i][i] = 1;
    }

    // double, because with float the last digit was sometimes wrong
    Table square = a.toTable();   // A, A^2, A^4, A^8 ...
    while (exponent > 0) {
        if (exponent % 2 == 1) {
            answer = multiplyTables(answer, square);
        }
        exponent = exponent / 2;
        if (exponent > 0) {
            square = multiplyTables(square, square);
        }
    }
    return result.fromTable(answer);
}

Matrix transpose(const Matrix& a) {
    Matrix flipped(a.getCols(), a.getRows());
    for (int r = 0; r < a.getRows(); r++) {
        for (int c = 0; c < a.getCols(); c++) {
            flipped.set(c, r, a.get(r, c));
        }
    }
    return flipped;
}
