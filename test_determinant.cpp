#include <iostream>
#include <cmath>
#include <string>
using namespace std;

class Complex {
private:
    float real;
    float imaginary;
public:
    Complex() : real(0), imaginary(0) {}
    Complex(float x, float y) : real(x), imaginary(y) {}
    void setValue(float r, float i) {
        real = r;
        imaginary = i;
    }
    float getReal() const { return real; }
    float getImaginary() const { return imaginary; }

    Complex operator+(const Complex& z) const {
        return Complex(real + z.real, imaginary + z.imaginary);
    }
    Complex operator-(const Complex& z) const {
        return Complex(real - z.real, imaginary - z.imaginary);
    }
    Complex operator*(const Complex& z) const {
        float a = (real * z.real) - (imaginary * z.imaginary);
        float b = (real * z.imaginary) + (imaginary * z.real);
        return Complex(a, b);
    }
    Complex operator/(const Complex& z) const {
        float denominator = (z.real * z.real) + (z.imaginary * z.imaginary);
        if (denominator == 0) {
            throw std::runtime_error("ERROR");
        }
        float a = ((real * z.real) + (imaginary * z.imaginary)) / denominator;
        float b = ((imaginary * z.real) - (real * z.imaginary)) / denominator;
        return Complex(a, b);
    }
};

ostream& operator<<(ostream& out, const Complex& z) {
    float realPart = (std::abs(z.getReal()) < 1e-6) ? 0 : z.getReal();
    float imaginaryPart = (std::abs(z.getImaginary()) < 1e-6) ? 0 : z.getImaginary();
    if (imaginaryPart == 0) return out << realPart;
    if (realPart == 0) {
        return (imaginaryPart > 0) ? (out << "i" << imaginaryPart) : (out << "-i" << std::abs(imaginaryPart));
    }
    return (imaginaryPart > 0) ? (out << realPart << "+i" << imaginaryPart)
        : (out << realPart << "-i" << std::abs(imaginaryPart));
}

bool isSquareMatrix(int rows, int cols) {
    return (rows > 0 && rows <= 100 && rows == cols);
}

float complexMagnitudeSq(const Complex& z) {
    float r = z.getReal();
    float im = z.getImaginary();
    return (r * r) + (im * im);
}

Complex calculateDeterminant(Complex mat[100][100], int rows, int cols, bool& isValid) {
    if (!isSquareMatrix(rows, cols)) {
        isValid = false;
        return Complex(0, 0);
    }

    isValid = true;
    int n = rows;
    Complex temp[100][100];
    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < n; ++c) {
            temp[r][c] = mat[r][c];
        }
    }

    Complex det(1.0f, 0.0f);
    const float EPSILON = 1e-12f;

    for (int i = 0; i < n; ++i) {
        int pivotRow = i;
        float maxMag = complexMagnitudeSq(temp[i][i]);
        for (int row = i + 1; row < n; ++row) {
            float mag = complexMagnitudeSq(temp[row][i]);
            if (mag > maxMag) {
                maxMag = mag;
                pivotRow = row;
            }
        }

        if (maxMag < EPSILON) {
            return Complex(0, 0);
        }

        if (pivotRow != i) {
            for (int col = i; col < n; ++col) {
                Complex swapTemp = temp[i][col];
                temp[i][col] = temp[pivotRow][col];
                temp[pivotRow][col] = swapTemp;
            }
            det = Complex(-det.getReal(), -det.getImaginary());
        }

        det = det * temp[i][i];

        for (int row = i + 1; row < n; ++row) {
            Complex factor = temp[row][i] / temp[i][i];
            for (int col = i + 1; col < n; ++col) {
                temp[row][col] = temp[row][col] - (factor * temp[i][col]);
            }
        }
    }

    return det;
}

void runTest(const string& testName, Complex mat[100][100], int rows, int cols, float expReal, float expImag, bool expValid) {
    bool isValid = false;
    Complex res = calculateDeterminant(mat, rows, cols, isValid);

    bool passed = (isValid == expValid) &&
        (!expValid || (abs(res.getReal() - expReal) < 1e-3f && abs(res.getImaginary() - expImag) < 1e-3f));

    cout << "[" << (passed ? "PASS" : "FAIL") << "] " << testName << " -> ";
    if (isValid) {
        cout << "Det = " << res << " (Expected: " << Complex(expReal, expImag) << ")\n";
    }
    else {
        cout << "ERROR (Expected: Invalid / Non-Square)\n";
    }
}

int main() {
    Complex m[100][100];

    // Test 1: 2x2 Real Matrix -> (4*2) - (3*1) = 5
    m[0][0] = Complex(4.0f, 0); m[0][1] = Complex(3.0f, 0);
    m[1][0] = Complex(1.0f, 0); m[1][1] = Complex(2.0f, 0);
    runTest("2x2 Real Matrix", m, 2, 2, 5.0f, 0.0f, true);

    // Test 2: 2x2 Complex Matrix -> -7 + i12
    m[0][0] = Complex(1.0f, 2.0f); m[0][1] = Complex(2.0f, 0.0f);
    m[1][0] = Complex(1.0f, -1.0f); m[1][1] = Complex(3.0f, 4.0f);
    runTest("2x2 Complex Matrix", m, 2, 2, -7.0f, 12.0f, true);

    // Test 3: 3x3 Singular Matrix -> Det = 0
    m[0][0] = Complex(1, 0); m[0][1] = Complex(2, 0); m[0][2] = Complex(3, 0);
    m[1][0] = Complex(2, 0); m[1][1] = Complex(4, 0); m[1][2] = Complex(6, 0);
    m[2][0] = Complex(7, 0); m[2][1] = Complex(8, 0); m[2][2] = Complex(9, 0);
    runTest("3x3 Singular Matrix", m, 3, 3, 0.0f, 0.0f, true);

    // Test 4: Non-Square Matrix (2x3) -> Should fail square check
    runTest("2x3 Non-Square Matrix", m, 2, 3, 0.0f, 0.0f, false);

    // Test 5: 100x100 Identity Matrix -> Det = 1
    Complex m100[100][100];
    for (int i = 0; i < 100; ++i) {
        m100[i][i] = Complex(1.0f, 0.0f);
    }
    runTest("100x100 Identity Matrix", m100, 100, 100, 1.0f, 0.0f, true);

    return 0;
}