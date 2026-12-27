// main.cpp
// Member: Roger Fady Safwat - 2501381
// The main program: read the input, calculate, print the result or ERROR.

#include "Formatter.h"
#include "InputReader.h"
#include "LinearAlgebra.h"
#include "Operations.h"
#include "Parser.h"
#include <iostream>

// T, D, I
bool runOneMatrix(char op, const Matrix& a, string& output) {
    if (op == 'T') {
        output = formatMatrix(transpose(a));
        return true;
    }
    if (op == 'D') {
        complex<float> value;
        if (!determinant(a, value)) {
            return false;
        }
        output = formatComplex(value);
        return true;
    }
    Matrix result;
    if (!inverse(a, result)) {
        return false;
    }
    output = formatMatrix(result);
    return true;
}

// + - * / ^
bool runTwoInputs(char op, const Matrix& a, const string& secondText, string& output) {
    Matrix result;
    if (op == '^') {
        int exponent;
        if (!parsePower(secondText, exponent) || !power(a, exponent, result)) {
            return false;
        }
        output = formatMatrix(result);
        return true;
    }

    Matrix b;
    if (!parseMatrix(secondText, b)) {
        return false;
    }
    bool ok = false;
    if (op == '+') {
        ok = add(a, b, result);
    } else if (op == '-') {
        ok = subtract(a, b, result);
    } else if (op == '*') {
        ok = multiply(a, b, result);
    } else if (op == '/') {
        ok = divide(a, b, result);
    }
    if (ok) {
        output = formatMatrix(result);
    }
    return ok;
}

// false = something is wrong
bool solve(string& output) {
    string line;
    Matrix a;
    if (!readNextLine(line) || !parseMatrix(line, a)) {
        return false;
    }

    if (!readNextLine(line)) {
        return false;
    }
    char op = line[0];
    string rest = trim(line.substr(1));   // text after the operator

    if (op == 'T' || op == 'D' || op == 'I') {
        if (rest != "") {
            return false;   // like "T 5"
        }
        return runOneMatrix(op, a, output);
    }

    if (op != '+' && op != '-' && op != '*' && op != '/' && op != '^') {
        return false;
    }
    // same line (Example 1) or next line (Example 2)
    if (rest == "" && !readNextLine(rest)) {
        return false;
    }
    return runTwoInputs(op, a, rest, output);
}

int main() {
    string output;
    if (solve(output)) {
        cout << output << endl;
    } else {
        cout << "ERROR" << endl;
    }
    return 0;
}
