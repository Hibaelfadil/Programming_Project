// test_transpose_multiply_power.cpp - mariam
#include <iostream>
#include <string>
#include <sstream>
#include <cmath>
#include <stdexcept>
using namespace std;

// ---------- class Complex and its operator: written by Lujane   ----------

class Complex{
    private:
        float real;
        float imaginary;
    public:
    Complex() : real(0), imaginary(0) {}
    Complex(float x, float y) : real(x), imaginary(y) {}
    void setValue(float r, float i){
        real = r;
        imaginary = i;
    }
    float getReal() const{
        return real;
    }
    float getImaginary() const{
        return imaginary;
    }
    Complex operator+(const Complex& z) const {
        Complex zz;
        zz.real = real + z.real;
        zz.imaginary = imaginary + z.imaginary;
        return zz;
    }
    Complex operator-(const Complex& z) const{
        Complex zz;
        zz.real = real - z.real;
        zz.imaginary = imaginary - z.imaginary;
        return zz;
    }
    Complex operator*(const Complex& z) const{
        float a = (real * z.real) - (imaginary * z.imaginary);
        float b = (real * z.imaginary) + (imaginary * z.real);
        return Complex(a, b);
    }
    Complex operator/(const Complex& z) const {
        float denominator = (z.real * z.real) + (z.imaginary * z.imaginary);
        if (denominator == 0){
            throw std::runtime_error("ERROR");
        }
        float a = ((real * z.real) + (imaginary * z.imaginary)) / denominator;
        float b = ((imaginary * z.real) - (real * z.imaginary)) / denominator;
        return Complex(a, b);
    }
};

ostream& operator<<(ostream& out, const Complex& z){
    float realPart = z.getReal();
    float imaginaryPart = z.getImaginary();
    if(std::abs(realPart) < 1e-6){
        realPart = 0;
    }
    if(std::abs(imaginaryPart) < 1e-6){
        imaginaryPart = 0;
    }
    if(imaginaryPart == 0){
        return out << realPart;
    }
    if(realPart == 0){
        if(imaginaryPart > 0){
            return out << "i" << imaginaryPart;}
        else{
            return out << "-i" << std::abs(imaginaryPart);
        }
    }
    if(imaginaryPart > 0){
        return out << realPart << "+i" << imaginaryPart;
    }
    else{
        return out << realPart << "-i" << std::abs(imaginaryPart);
    }}

// ---------- My functions ----------
// Copies the used part (rows x cols) of one matrix into another matrix.
void copy_matrix(const Complex from[100][100], int rows, int cols, Complex to[100][100]){
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            to[i][j] = from[i][j];
        }
    }
}

// Transpose: every row of A becomes a column of result.
// A is rows x cols, so result is cols x rows.
void transpose(const Complex A[100][100], int rows, int cols, Complex result[100][100]){
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            result[j][i] = A[i][j];
        }
    }
}

// Multiply: result = A * B. The result is rowsA x colsB.
// Returns false if the sizes do not match (the program must then print ERROR).
// result must be a different array from A and B.
bool multiply(const Complex A[100][100], int rowsA, int colsA,
              const Complex B[100][100], int rowsB, int colsB,
              Complex result[100][100]){
    if(colsA != rowsB){
        return false;
    }
    for(int i = 0; i < rowsA; i++){
        for(int j = 0; j < colsB; j++){
            Complex sum; // starts at 0
            for(int k = 0; k < colsA; k++){
                sum = sum + A[i][k] * B[k][j];
            }
            result[i][j] = sum;
        }
    }
    return true;
}

// Converts the text the user typed for the power into an int.
// Returns false if it is not a positive integer: "-2", "2.5", "0", "abc" or empty.
bool parse_power(const string& text, int& p){
    if(text.empty() || text.length() > 9){ // more than 9 digits may not fit in an int
        return false;
    }
    for(size_t i = 0; i < text.length(); i++){
        if(text[i] < '0' || text[i] > '9'){
            return false;
        }
    }
    p = stoi(text);
    return p >= 1;
}

// Power: result = A * A * ... * A (p times).
// Returns false if A is not square or p is not positive (the program must then print ERROR).
// result must be a different array from A.
bool power(const Complex A[100][100], int rows, int cols, int p, Complex result[100][100]){
    if(rows != cols || p < 1){
        return false;
    }
    Complex temp[100][100];
    copy_matrix(A, rows, cols, result); // result = A, which is A to the power 1
    for(int step = 2; step <= p; step++){
        multiply(result, rows, cols, A, rows, cols, temp); // temp = result * A
        copy_matrix(temp, rows, cols, result);             // result = temp
    }
    return true;
}

int passed = 0;
int failed = 0;

// Turns a matrix into text such as [1 4;-2.5 5.2], so it can be compared and printed.
string show_matrix(const Complex M[100][100], int rows, int cols){
    ostringstream out;
    out << "[";
    for(int i = 0; i < rows; i++){
        if(i > 0){
            out << ";";
        }
        for(int j = 0; j < cols; j++){
            if(j > 0){
                out << " ";
            }
            out << M[i][j];
        }
    }
    out << "]";
    return out.str();
}

// Compares what we expected with what we got, and prints PASS or FAIL.
void check(const string& name, const string& expected, const string& actual){
    cout << name << endl;
    cout << "  Expected: " << expected << endl;
    cout << "  Actual:   " << actual << endl;
    if(expected == actual){
        cout << "  PASS" << endl;
        passed++;
    }
    else{
        cout << "  FAIL" << endl;
        failed++;
    }
}

// runs one function and returns the answer as text, or "ERROR".
string run_transpose(const Complex A[100][100], int rows, int cols){
    Complex result[100][100];
    transpose(A, rows, cols, result);
    return show_matrix(result, cols, rows); // the sizes are swapped
}

string run_multiply(const Complex A[100][100], int rowsA, int colsA,
                    const Complex B[100][100], int rowsB, int colsB){
    Complex result[100][100];
    if(!multiply(A, rowsA, colsA, B, rowsB, colsB, result)){
        return "ERROR";
    }
    return show_matrix(result, rowsA, colsB);
}

string run_power(const Complex A[100][100], int rows, int cols, const string& powerText){
    Complex result[100][100];
    int p = 0;
    if(!parse_power(powerText, p) || !power(A, rows, cols, p, result)){
        return "ERROR";
    }
    return show_matrix(result, rows, cols);
}

// ---------- The tests ----------

int main(){
    // Complex(real, imaginary), so Complex(4, 0) is the normal number 4.
    // S = [1 -2.5;4 5.2] is the square matrix used in the assignment examples.
    Complex S[100][100] = {
        {Complex(1, 0), Complex(-2.5, 0)},
        {Complex(4, 0), Complex(5.2f, 0)}
    };
    // R = [1 2 3;4 5 6] is not square: 2 rows, 3 columns.
    Complex R[100][100] = {
        {Complex(1, 0), Complex(2, 0), Complex(3, 0)},
        {Complex(4, 0), Complex(5, 0), Complex(6, 0)}
    };
    // Q = [1 2;3 4;5 6] has 3 rows, 2 columns.
    Complex Q[100][100] = {
        {Complex(1, 0), Complex(2, 0)},
        {Complex(3, 0), Complex(4, 0)},
        {Complex(5, 0), Complex(6, 0)}
    };
    // C = [1+i2 3;i1 2-i1] has complex values.
    Complex C[100][100] = {
        {Complex(1, 2), Complex(3, 0)},
        {Complex(0, 1), Complex(2, -1)}
    };

    cout << "===== TRANSPOSE =====" << endl;
    check("Square matrix (Example 3)", "[1 4;-2.5 5.2]", run_transpose(S, 2, 2));
    check("2x3 becomes 3x2", "[1 4;2 5;3 6]", run_transpose(R, 2, 3));
    check("Complex values", "[1+i2 i1;3 2-i1]", run_transpose(C, 2, 2));

    cout << "===== MULTIPLY =====" << endl;
    check("2x3 times 3x2 gives 2x2", "[22 28;49 64]", run_multiply(R, 2, 3, Q, 3, 2));
    check("3x2 times 2x3 gives 3x3", "[9 12 15;19 26 33;29 40 51]", run_multiply(Q, 3, 2, R, 2, 3));
    check("Complex values", "[-3+i7 9+i3;-1+i3 3-i1]", run_multiply(C, 2, 2, C, 2, 2));
    check("Sizes do not match: 2x3 times 2x3", "ERROR", run_multiply(R, 2, 3, R, 2, 3));

    cout << "===== POWER =====" << endl;
    check("Power 2 (Example 2)", "[-9 -15.5;24.8 17.04]", run_power(S, 2, 2, "2"));
    check("Power 1 gives the same matrix", "[1 -2.5;4 5.2]", run_power(S, 2, 2, "1"));
    check("Power 3", "[-71 -58.1;92.96 26.608]", run_power(S, 2, 2, "3"));
    check("Complex values, power 2", "[-3+i7 9+i3;-1+i3 3-i1]", run_power(C, 2, 2, "2"));
    check("Matrix is not square", "ERROR", run_power(R, 2, 3, "2"));
    check("Negative power", "ERROR", run_power(S, 2, 2, "-2"));
    check("Float power", "ERROR", run_power(S, 2, 2, "2.5"));
    check("Zero power", "ERROR", run_power(S, 2, 2, "0"));
    check("Power is not a number", "ERROR", run_power(S, 2, 2, "abc"));

    cout << "=====================" << endl;
    cout << "Passed: " << passed << "  Failed: " << failed << endl;
    return 0;
}
