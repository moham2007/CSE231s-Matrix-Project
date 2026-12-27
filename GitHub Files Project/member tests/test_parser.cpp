// test_parser.cpp
// Member: Martin Osama Nasif - 2501330
// Tests parseReal, parseComplex and parseMatrix.

#include <iostream>
#include "../src/Formatter.h"
#include "../src/Parser.h"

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

string testNumber(string text) {
    complex<double> value;
    if (!parseComplex(text, value)) {
        return "ERROR";
    }
    return formatComplex(complex<float>(value));
}

string testMatrix(string text) {
    Matrix m;
    if (!parseMatrix(text, m)) {
        return "ERROR";
    }
    return formatMatrix(m);
}

int main() {
    // every way to write one number
    check("-2.5", "-2.5", testNumber("-2.5"));
    check("3+4i", "3+4i", testNumber("3+4i"));
    check("3-4j", "3-4i", testNumber("3-4j"));
    check("4i+3", "3+4i", testNumber("4i+3"));
    check("i", "0+1i", testNumber("i"));
    check("-j", "0-1i", testNumber("-j"));
    check("(1,-2)", "1-2i", testNumber("(1,-2)"));

    // wrong numbers
    check("1.2.3", "ERROR", testNumber("1.2.3"));
    check("12abc", "ERROR", testNumber("12abc"));
    check("1+2", "ERROR", testNumber("1+2"));
    check("1+2i+3", "ERROR", testNumber("1+2i+3"));

    // matrices
    check("[1 -2.5;4 5.2]", "[1 -2.5;4 5.2]", testMatrix("[1 -2.5;4 5.2]"));
    check("[1 2+i;-j 4]", "[1 2+1i;0-1i 4]", testMatrix("[1 2+i;-j 4]"));

    // wrong matrices
    check("[1 -2.5 10;4 5.2]", "ERROR", testMatrix("[1 -2.5 10;4 5.2]"));   // Example 6
    check("[1 2;3 4", "ERROR", testMatrix("[1 2;3 4"));
    check("[1 2;]", "ERROR", testMatrix("[1 2;]"));
    check("[]", "ERROR", testMatrix("[]"));

    cout << passed << " of " << total << " tests passed" << endl;
    return 0;
}
