// test_format.cpp
// Member: Roger Fady Safwat - 2501381
// Tests formatReal, formatComplex, formatMatrix, trim and parsePower.

#include <iostream>
#include "../src/Formatter.h"
#include "../src/InputReader.h"

int passed = 0;
int total = 0;

void check(string name, string expected, string actual) {
    total++;
    cout << name << "   Expected: " << expected << "   Actual: " << actual;
    if (actual == expected) {
        passed++;
        cout << "   PASS" << endl;
    } else {
        cout << "   FAIL" << endl;
    }
}

string testPower(string text) {
    int exponent;
    if (!parsePower(text, exponent)) {
        return "ERROR";
    }
    return "accepted";
}

int main() {
    // real numbers
    check("13.2", "13.2", formatReal(13.2f));
    check("5.0", "5", formatReal(5.0f));
    check("1/3", "0.3333", formatReal(1.0f / 3));
    check("-0.00001", "0", formatReal(-0.00001f));   // never -0
    check("12345.67", "12345.67", formatReal(12345.67f));
    check("100", "100", formatReal(100));            // these zeros must stay

    // complex numbers
    check("3 and 0", "3", formatComplex(complex<float>(3, 0)));
    check("1 and -2.5", "1-2.5i", formatComplex(complex<float>(1, -2.5f)));
    check("0 and 1", "0+1i", formatComplex(complex<float>(0, 1)));

    // a matrix
    Matrix m(2, 2);
    m.set(0, 0, 1);
    m.set(0, 1, -2.5);
    m.set(1, 0, 4);
    m.set(1, 1, complex<double>(0, 2));
    check("matrix", "[1 -2.5;4 0+2i]", formatMatrix(m));

    // spaces and powers
    check("trim", "T", trim("  T \r"));
    check("power 2", "accepted", testPower("2"));
    check("power 0", "ERROR", testPower("0"));
    check("power -2", "ERROR", testPower("-2"));
    check("power 2.0", "ERROR", testPower("2.0"));

    cout << passed << " of " << total << " tests passed" << endl;
    return 0;
}
