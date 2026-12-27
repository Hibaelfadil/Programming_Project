// Person 2: Matrix-to-string serializer, addition (+), subtraction (-)
//
// Project rules that apply to this part:
//  - Format: [10 2.13 3;-5 0 4;16.5 1 8]  (space between columns, ; between rows)
//  - Size up to 100 x 100, all values are float, complex values supported
//  - Invalid sizes: print ERROR and exit
//  - No extra spaces or text in the output
#ifndef MATRIX_OPS_H
#define MATRIX_OPS_H

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <cstdlib>
using namespace std;

const int MAX_SIZE = 100;

struct Matrix {
    int rows;
    int cols;
    float real[MAX_SIZE][MAX_SIZE];
    float imag[MAX_SIZE][MAX_SIZE];
};

// Prints ERROR and ends the program
inline void printErrorAndExit() {
    cout << "ERROR";
    exit(0);
}

// One float -> string, rounded to 4 decimals, without trailing zeros
inline string numberToString(float value) {
    ostringstream ss;
    ss << fixed << setprecision(4) << value;
    string s = ss.str();
    if (s.find('.') != string::npos) {
        while (s[s.size() - 1] == '0')
            s.erase(s.size() - 1);
        if (s[s.size() - 1] == '.')
            s.erase(s.size() - 1);
    }
    if (s == "-0")   // tiny negative values round to -0
        s = "0";
    return s;
}

// One element: 3   4i   3+4i   3-4i
inline string elementToString(float re, float im) {
    string r = numberToString(re);
    string i = numberToString(im);
    if (i == "0")            // no imaginary part (after rounding)
        return r;
    if (r == "0")            // pure imaginary
        return i + "i";
    if (i[0] == '-')         // the minus sign is already there
        return r + i + "i";
    return r + "+" + i + "i";
}

// Whole matrix -> [a b;c d]
inline string matrixToString(const Matrix &m) {
    ostringstream ss;
    ss << '[';
    for (int r = 0; r < m.rows; r++) {
        if (r > 0)
            ss << ';';
        for (int c = 0; c < m.cols; c++) {
            if (c > 0)
                ss << ' ';
            ss << elementToString(m.real[r][c], m.imag[r][c]);
        }
    }
    ss << ']';
    return ss.str();
}

// True if both matrices have the same valid size
inline bool sameSize(const Matrix &a, const Matrix &b) {
    return a.rows == b.rows && a.cols == b.cols &&
           a.rows >= 1 && a.rows <= MAX_SIZE &&
           a.cols >= 1 && a.cols <= MAX_SIZE;
}

// result = a + b
inline void addMatrices(const Matrix &a, const Matrix &b, Matrix &result) {
    if (!sameSize(a, b))
        printErrorAndExit();
    result.rows = a.rows;
    result.cols = a.cols;
    for (int r = 0; r < a.rows; r++) {
        for (int c = 0; c < a.cols; c++) {
            result.real[r][c] = a.real[r][c] + b.real[r][c];
            result.imag[r][c] = a.imag[r][c] + b.imag[r][c];
        }
    }
}

// result = a - b
inline void subtractMatrices(const Matrix &a, const Matrix &b, Matrix &result) {
    if (!sameSize(a, b))
        printErrorAndExit();
    result.rows = a.rows;
    result.cols = a.cols;
    for (int r = 0; r < a.rows; r++) {
        for (int c = 0; c < a.cols; c++) {
            result.real[r][c] = a.real[r][c] - b.real[r][c];
            result.imag[r][c] = a.imag[r][c] - b.imag[r][c];
        }
    }
}

#endif