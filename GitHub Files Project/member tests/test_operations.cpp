// test_operations.cpp
// Member: Rzan Mohamed Sayed Ahmed - 2501262
// Tests the class Matrix and add, subtract, multiply, power and transpose.

#include <iostream>
#include "../src/Formatter.h"
#include "../src/Operations.h"
#include "../src/Parser.h"

int passed = 0;
int total = 0;

void check(string name, string expected, string actual) {
    total++;
    cout << name << endl;
    cout << "   Expected: " << expected << endl;
    cout << "   Actual:   " << actual << endl;
    if (actual == expected) {
        passed++;
        cout << "   PASS" << endl;
    } else {
        cout << "   FAIL" << endl;
    }
}

// Makes a matrix from text, so that the tests are easy to read.
Matrix make(string text) {
    Matrix m;
    parseMatrix(text, m);
    return m;
}

// The functions return false for an error. Then the program prints ERROR.
string show(bool ok, const Matrix& result) {
    if (!ok) {
        return "ERROR";
    }
    return formatMatrix(result);
}

int main() {
    Matrix a = make("[1 -2.5;4 5.2]");
    Matrix result;
    bool ok;

    ok = add(make("[1 -2.5 3;4 5.25 6;7 8 9.12]"), make("[3 4.2 10.2;12 -1 0;67 2 13]"), result);
    check("add (Example 1)", "[4 1.7 13.2;16 4.25 6;74 10 22.12]", show(ok, result));

    ok = subtract(make("[5 6;7 8]"), make("[1 2;3 10]"), result);
    check("subtract", "[4 4;4 -2]", show(ok, result));

    ok = multiply(make("[1 2 3;4 5 6]"), make("[1 0;0 1;2 2]"), result);
    check("multiply 2x3 by 3x2", "[7 8;16 17]", show(ok, result));

    ok = multiply(make("[1+2i]"), make("[3-1i]"), result);
    check("multiply complex", "[5+5i]", show(ok, result));

    ok = power(a, 2, result);
    check("power (Example 2)", "[-9 -15.5;24.8 17.04]", show(ok, result));

    ok = power(make("[1 1;0 1]"), 13, result);
    check("power 13", "[1 13;0 1]", show(ok, result));

    check("transpose (Example 3)", "[1 4;-2.5 5.2]", formatMatrix(transpose(a)));

    ok = add(a, make("[1 2 3]"), result);
    check("add with different sizes", "ERROR", show(ok, result));

    ok = power(make("[1 2 3;4 5 6]"), 2, result);
    check("power of a non-square matrix", "ERROR", show(ok, result));

    cout << passed << " of " << total << " tests passed" << endl;
    return 0;
}
