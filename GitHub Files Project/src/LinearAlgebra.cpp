// LinearAlgebra.cpp
// Member: Mohamed Mostafa Mohamed Abdrabou - 2501301

#include "LinearAlgebra.h"
#include "Operations.h"
#include <cmath>
#include <utility>

// partial pivoting: the row with the biggest value, -1 if all are zero
int findPivotRow(const Table& table, int col) {
    int best = -1;
    double bestSize = 0;
    for (int r = col; r < (int)table.size(); r++) {
        double size = abs(table[r][col]);
        if (size > bestSize) {
            best = r;
            bestSize = size;
        }
    }
    return best;
}

// target row = target row - factor * source row
void subtractRow(Table& table, int target, int source, complex<double> factor) {
    for (size_t c = 0; c < table[target].size(); c++) {
        table[target][c] = table[target][c] - factor * table[source][c];
    }
}

// 0.1 is not exact in float, so [0.1 0.7;0.3 2.1] gives a very small pivot
// and not 0, and the inverse has huge numbers. This function finds that.
bool isAlmostSingular(const Matrix& a, const Table& inverseTable) {
    double danger = 0;
    for (int r = 0; r < a.getRows(); r++) {
        for (int c = 0; c < a.getCols(); c++) {
            complex<double> value = a.get(r, c);
            bool isWhole = value.real() == floor(value.real()) &&
                           value.imag() == floor(value.imag());
            // whole numbers are exact in float, others are not
            double rounding = 1e-7;
            if (isWhole) {
                rounding = 1e-12;
            }
            danger = danger + rounding * abs(value) * abs(inverseTable[c][r]);
        }
    }
    return danger >= 1;
}

// Gauss-Jordan: [A | I] -> [I | inverse of A]
// det = all the pivots multiplied. Returns false if singular.
bool eliminate(const Matrix& a, Table& inverseTable, complex<double>& det) {
    int n = a.getRows();
    Table table = a.toTable();
    for (int r = 0; r < n; r++) {
        table[r].resize(2 * n);   // new cells = 0
        table[r][n + r] = 1;      // identity on the right
    }

    det = 1;
    for (int col = 0; col < n; col++) {
        int pivotRow = findPivotRow(table, col);
        if (pivotRow == -1) {
            return false;
        }
        if (pivotRow != col) {
            swap(table[pivotRow], table[col]);
            det = -det;   // swap changes the sign
        }

        complex<double> pivot = table[col][col];
        det = det * pivot;
        for (int c = 0; c < 2 * n; c++) {
            table[col][c] = table[col][c] / pivot;   // pivot becomes 1
        }

        // zeros above and below the pivot
        for (int r = 0; r < n; r++) {
            if (r != col) {
                subtractRow(table, r, col, table[r][col]);
            }
        }
    }

    // right half = inverse
    inverseTable = Table(n, vector< complex<double> >(n));
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            inverseTable[r][c] = table[r][n + c];
        }
    }
    return !isAlmostSingular(a, inverseTable);
}

bool determinant(const Matrix& a, complex<float>& result) {
    if (!a.isSquare()) {
        return false;
    }
    Table inverseTable;   // not used here
    complex<double> det;
    if (!eliminate(a, inverseTable, det)) {
        det = 0;   // singular, so det is 0 (not an error)
    }
    if (!fitsInFloat(det)) {
        return false;
    }
    result = complex<float>(det);
    return true;
}

bool inverse(const Matrix& a, Matrix& result) {
    if (!a.isSquare()) {
        return false;
    }
    Table inverseTable;
    complex<double> det;
    if (!eliminate(a, inverseTable, det)) {
        return false;
    }
    return result.fromTable(inverseTable);
}

bool divide(const Matrix& a, const Matrix& b, Matrix& result) {
    if (!b.isSquare() || a.getCols() != b.getRows()) {
        return false;
    }
    Table inverseOfB;
    complex<double> det;
    if (!eliminate(b, inverseOfB, det)) {
        return false;
    }
    // use the double inverse, or A / A can give 1.0001
    return result.fromTable(multiplyTables(a.toTable(), inverseOfB));
}
