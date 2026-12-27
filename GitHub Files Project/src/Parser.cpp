// Parser.cpp
// Member: Martin Osama Nasif - 2501330

#include "Parser.h"
#include <cstdlib>

bool parseReal(const string& text, double& value) {
    // atof reads "12abc" as 12 with no error, so check every character first
    int digits = 0;
    int points = 0;
    for (size_t i = 0; i < text.length(); i++) {
        char ch = text[i];
        if (ch >= '0' && ch <= '9') {
            digits++;
        } else if (ch == '.') {
            points++;
        } else if ((ch == '+' || ch == '-') && i == 0) {
            // sign is ok only at the start
        } else {
            return false;
        }
    }
    if (digits == 0 || points > 1) {
        return false;
    }
    value = atof(text.c_str());
    return true;
}

// one part of a complex number: "3" or "-2.5i" or "j"
bool parsePart(string text, double& value, bool& isImaginary) {
    isImaginary = false;
    if (text == "") {
        return false;
    }
    char last = text[text.length() - 1];
    if (last != 'i' && last != 'j') {
        return parseReal(text, value);
    }

    isImaginary = true;
    text = text.substr(0, text.length() - 1);   // remove the i
    if (text == "" || text == "+") {            // i = 1i
        value = 1;
        return true;
    }
    if (text == "-") {                          // -i = -1i
        value = -1;
        return true;
    }
    return parseReal(text, value);
}

// (a,b)
bool parsePair(const string& text, complex<double>& value) {
    size_t comma = text.find(',');
    if (comma == string::npos || text[text.length() - 1] != ')') {
        return false;
    }
    string first = text.substr(1, comma - 1);
    string second = text.substr(comma + 1, text.length() - comma - 2);
    double re, im;
    if (!parseReal(first, re) || !parseReal(second, im)) {
        return false;
    }
    value = complex<double>(re, im);
    return true;
}

bool parseComplex(const string& text, complex<double>& value) {
    if (text == "") {
        return false;
    }
    if (text[0] == '(') {
        return parsePair(text, value);
    }

    // find the sign in the middle, start from 1 because of -3+2i
    size_t middle = 0;
    for (size_t i = 1; i < text.length(); i++) {
        if (text[i] == '+' || text[i] == '-') {
            middle = i;
        }
    }

    double first, second;
    bool firstIsImaginary, secondIsImaginary;

    if (middle == 0) {   // only one part, 5 or 4i
        if (!parsePart(text, first, firstIsImaginary)) {
            return false;
        }
        if (firstIsImaginary) {
            value = complex<double>(0, first);
        } else {
            value = complex<double>(first, 0);
        }
        return true;
    }

    // two parts: 3-2i -> "3" and "-2i"
    if (!parsePart(text.substr(0, middle), first, firstIsImaginary) ||
        !parsePart(text.substr(middle), second, secondIsImaginary)) {
        return false;
    }
    // 1+2 and i+2i are wrong
    if (firstIsImaginary == secondIsImaginary) {
        return false;
    }
    if (firstIsImaginary) {
        value = complex<double>(second, first);
    } else {
        value = complex<double>(first, second);
    }
    return true;
}

bool parseMatrix(const string& text, Matrix& result) {
    int length = (int)text.length();
    if (length < 2 || text[0] != '[' || text[length - 1] != ']') {
        return false;
    }

    Table table;                     // finished rows
    vector< complex<double> > row;   // current row
    string word;                     // current number

    for (int i = 1; i < length; i++) {
        char ch = text[i];
        bool endOfRow = (ch == ';' || i == length - 1);
        bool isSpace = (ch == ' ' || ch == '\t');

        if (!endOfRow && !isSpace) {
            word = word + ch;
            continue;
        }

        // the number is finished (word is empty if there are two spaces)
        if (word != "") {
            complex<double> value;
            if (!parseComplex(word, value)) {
                return false;
            }
            row.push_back(value);
            word = "";
        }

        if (endOfRow) {
            // empty row, or not the same length as the first row
            if (row.empty() || (!table.empty() && row.size() != table[0].size())) {
                return false;
            }
            table.push_back(row);
            row.clear();
        }
    }

    if (table.size() > MAX_SIZE || table[0].size() > MAX_SIZE) {
        return false;
    }
    return result.fromTable(table);   // false if a number is too big
}
