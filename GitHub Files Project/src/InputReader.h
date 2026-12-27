// InputReader.h
// Member: Roger Fady Safwat - 2501381

#ifndef INPUTREADER_H
#define INPUTREADER_H

#include <string>
using namespace std;

// removes the spaces from both ends
string trim(const string& text);

// skips empty lines, false if the input ended
bool readNextLine(string& line);

// the number after ^, must be a positive integer
bool parsePower(const string& text, int& exponent);

#endif
