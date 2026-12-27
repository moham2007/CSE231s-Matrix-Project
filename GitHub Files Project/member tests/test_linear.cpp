// test_linear.cpp
// Member: Mohamed Mostafa Mohamed Abdrabou - 2501301
// Tests determinant, inverse and divide.

#include <iostream>
#include "../src/Formatter.h"
#include "../src/LinearAlgebra.h"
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

// Each of these three runs one operator and returns what would be printed.

string testDeterminant(string text) {
    Matrix a;
    complex<float> result;
    if (!parseMatrix(text, a) || !determinant(a, result)) {
        return "ERROR";
    }
    return formatComplex(result);
}

string testInverse(string text) {
    Matrix a, result;
    if (!parseMatrix(text, a) || !inverse(a, result)) {
        return "ERROR";
    }
    return formatMatrix(result);
}

string testDivide(string first, string second) {
    Matrix a, b, result;
    if (!parseMatrix(first, a) || !parseMatrix(second, b) || !divide(a, b, result)) {
        return "ERROR";
    }
    return formatMatrix(result);
}

int main() {
    check("determinant (Example 4)", "15.2", testDeterminant("[1 -2.5;4 5.2]"));
    check("determinant that needs a row swap", "-1", testDeterminant("[0 1;1 0]"));
    check("determinant of a singular matrix", "0", testDeterminant("[1 2 3;4 5 6;7 8 9]"));
    check("determinant, complex", "1+3i", testDeterminant("[1+2i 3;1 2-i]"));

    check("inverse (Example 5)", "[0.3421 0.1645;-0.2632 0.0658]", testInverse("[1 -2.5;4 5.2]"));
    check("inverse, complex", "[0-1i 0;0 0.5]", testInverse("[i 0;0 2]"));

    check("divide a matrix by itself", "[1 0;0 1]", testDivide("[1 -2.5;4 5.2]", "[1 -2.5;4 5.2]"));

    check("determinant, not square (Example 7)", "ERROR", testDeterminant("[1 -2.5 10;4 5.2 12]"));
    check("inverse of a singular matrix", "ERROR", testInverse("[1 2 3;4 5 6;7 8 9]"));
    check("divide by a singular matrix", "ERROR", testDivide("[1 2;3 4]", "[1 2;2 4]"));

    cout << passed << " of " << total << " tests passed" << endl;
    return 0;
}
