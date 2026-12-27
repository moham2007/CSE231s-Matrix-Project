// InputReader.cpp
// Member: Roger Fady Safwat - 2501381

#include "InputReader.h"
#include <iostream>

const int MAX_POWER = 1000000000;

string trim(const string& text) {
    // \r comes from windows files
    const string spaces = " \t\r";
    size_t first = text.find_first_not_of(spaces);
    if (first == string::npos) {
        return "";   // only spaces
    }
    size_t last = text.find_last_not_of(spaces);
    return text.substr(first, last - first + 1);
}

bool readNextLine(string& line) {
    while (getline(cin, line)) {
        line = trim(line);
        if (line != "") {
            return true;
        }
    }
    return false;
}

bool parsePower(const string& text, int& exponent) {
    if (text == "") {
        return false;
    }
    long long number = 0;
    for (size_t i = 0; i < text.length(); i++) {
        // "-2" and "2.5" also stop here
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        number = number * 10 + (text[i] - '0');
        if (number > MAX_POWER) {
            return false;
        }
    }
    if (number == 0) {
        return false;
    }
    exponent = (int)number;
    return true;
}
