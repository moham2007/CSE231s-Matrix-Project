// Formatter.cpp
// Member: Roger Fady Safwat - 2501381

#include "Formatter.h"
#include <cmath>
#include <iomanip>
#include <sstream>

const int MAX_DECIMALS = 4;
const int FLOAT_DIGITS = 7;   // float is correct for about 7 digits

string formatReal(float value) {
    double size = fabs((double)value);

    // digits before the point
    int digitsBefore = 1;
    double limit = 10;
    while (size >= limit) {
        digitsBefore++;
        limit = limit * 10;
    }

    // big numbers get fewer decimals: 12345.67 is stored as 12345.6699...
    int decimals = FLOAT_DIGITS - digitsBefore;
    if (decimals > MAX_DECIMALS) {
        decimals = MAX_DECIMALS;
    }
    if (decimals < 0) {
        decimals = 0;
    }

    // round
    double scale = pow(10.0, decimals);
    size = floor(size * scale + 0.5) / scale;

    ostringstream out;
    out << fixed << setprecision(decimals) << size;
    string text = out.str();

    // remove zeros: 13.2000 -> 13.2, 5.0000 -> 5
    if (decimals > 0) {
        while (text[text.length() - 1] == '0') {
            text = text.substr(0, text.length() - 1);
        }
        if (text[text.length() - 1] == '.') {
            text = text.substr(0, text.length() - 1);
        }
    }

    // add the sign at the end so we never print -0
    if (value < 0 && text != "0") {
        text = "-" + text;
    }
    return text;
}

string formatComplex(complex<float> value) {
    string realText = formatReal(value.real());
    string imagText = formatReal(value.imag());

    if (imagText == "0") {
        return realText;
    }
    if (imagText[0] == '-') {
        return realText + imagText + "i";   // already has the -
    }
    return realText + "+" + imagText + "i";
}

string formatMatrix(const Matrix& a) {
    string text = "[";
    for (int r = 0; r < a.getRows(); r++) {
        if (r > 0) {
            text = text + ";";
        }
        for (int c = 0; c < a.getCols(); c++) {
            if (c > 0) {
                text = text + " ";
            }
            text = text + formatComplex(a.get(r, c));
        }
    }
    return text + "]";
}
