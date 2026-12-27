//Code will be placed here
#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <sstream>
#include "matrix_ops.h"
#include <stdexcept> // not necessary but makes sure all compilers will be ale to compile the code
#include <cctype> // provides character classification eg isdigit , isspace
using namespace std;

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

/////////////////////////////////////////////////////////////////////////////
////////End of Complex class///// below is parser///////////////////////////

bool parse_float(const string& str, float& value){
    if(str.empty() || isspace(str[0])){
        return false;
    }
    if(str == "+" || str == "-"){
        return false;
    }
    try{
        size_t position = 0;
        value = std::stof(str, &position);
        return position == str.length();
    }
    catch(...){
        return false;
    }
}
bool parse_Complex(const string& token, Complex& result){
    if(token.empty()){
        return false;
    }
    size_t i_position = token.find('i');
    //Case 1: real number only:
    if(i_position == string::npos){
        float r = 0;
        if(!parse_float(token, r)){
            return false;
        }
        result.setValue(r, 0);
        return true;
    }
    if(token.find('i' , i_position + 1) != string::npos){
        return false;
    }
    string real_number = token.substr(0, i_position);
    string imaginary_number = token.substr(i_position + 1);

    if(imaginary_number.empty() || imaginary_number[0] == '+' || imaginary_number[0] == '-'){
        return false;
    }
    float imaginary_magnitude =0;
    if(!parse_float(imaginary_number, imaginary_magnitude)){
        return false;
    }
    //Case 2: imaginary number only:
    if(real_number.empty() || real_number == "+" || real_number == "-"){
        float sign = (real_number == "-")? -1.0f : 1.0f;
        result.setValue(0, sign*imaginary_magnitude);
        return true;
    }
    //Case 3: both real and imaginary parts:
    char signChar = real_number.back();
    if(signChar != '+' && signChar != '-'){
        return false; 
    }
    string realString = real_number.substr(0, real_number.length() -1);
    float realValue = 0;
    if(!parse_float(realString, realValue)){
        return false;
    }
    float sign = (signChar == '-') ? -1.0f : 1.0f;
    result.setValue(realValue, sign * imaginary_magnitude);
    return true;
}
/////////////////////////////////////////////////////////////////////////////
////////End of parser///////////// below is Determinant (Person #4)//////////

// Checks if the matrix is square and within 1..100 bounds
bool isSquareMatrix(int rows, int cols) {
    return (rows > 0 && rows <= 100 && rows == cols);
}

// Helper to get magnitude squared of a Complex number for partial pivoting
float complexMagnitudeSq(const Complex& z) {
    float r = z.getReal();
    float im = z.getImaginary();
    return (r * r) + (im * im);
}

// Computes the determinant of a Complex matrix up to 100x100
Complex calculateDeterminant(Complex mat[100][100], int rows, int cols, bool& isValid) {
    if (!isSquareMatrix(rows, cols)) {
        isValid = false;
        return Complex(0, 0);
    }

    isValid = true;
    int n = rows;

    // Copy into a temporary 100x100 matrix so the original Matrix is not modified
    Complex temp[100][100];
    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < n; ++c) {
            temp[r][c] = mat[r][c];
        }
    }

    Complex det(1.0f, 0.0f);
    const float EPSILON = 1e-12f;

    for (int i = 0; i < n; ++i) {
        // Partial pivoting: find row with largest magnitude in column i
        int pivotRow = i;
        float maxMag = complexMagnitudeSq(temp[i][i]);
        for (int row = i + 1; row < n; ++row) {
            float mag = complexMagnitudeSq(temp[row][i]);
            if (mag > maxMag) {
                maxMag = mag;
                pivotRow = row;
            }
        }

        // If pivot is zero, the matrix is singular (determinant = 0)
        if (maxMag < EPSILON) {
            return Complex(0, 0);
        }

        // Swap rows if needed (swapping flips the sign of the determinant)
        if (pivotRow != i) {
            for (int col = i; col < n; ++col) {
                Complex swapTemp = temp[i][col];
                temp[i][col] = temp[pivotRow][col];
                temp[pivotRow][col] = swapTemp;
            }
            det = Complex(-det.getReal(), -det.getImaginary());
        }

        det = det * temp[i][i];

        // Eliminate entries below the pivot
        for (int row = i + 1; row < n; ++row) {
            Complex factor = temp[row][i] / temp[i][i];
            for (int col = i + 1; col < n; ++col) {
                temp[row][col] = temp[row][col] - (factor * temp[i][col]);
            }
        }
    }

    return det;
}

////////////person 3 (mariam) transpose, multiply, power /////////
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
// Returns false if the sizes do not match (ERROR).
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
////////////////////person 3 End /////////////////////////////////////////////////////////////////

////////////Person 5: inverse and division///////////////////////////
float magnitude(const Complex& z){
    return sqrt(z.getReal() * z.getReal() + z.getImaginary() * z.getImaginary());
}

// Gauss-Jordan inverse. Returns false for rectangular or singular matrices.
bool inverse(const Complex A[100][100], int rows, int cols, Complex result[100][100]){
    if(rows != cols || rows == 0) return false;

    Complex aug[100][200];
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            aug[i][j] = A[i][j];
            aug[i][j + cols] = (i == j) ? Complex(1, 0) : Complex(0, 0);
        }
    }

    const float tolerance = 1e-6f;
    for(int col = 0; col < cols; col++){
        int pivotRow = col;
        for(int row = col + 1; row < rows; row++){
            if(magnitude(aug[row][col]) > magnitude(aug[pivotRow][col])) pivotRow = row;
        }
        if(magnitude(aug[pivotRow][col]) < tolerance) return false;

        if(pivotRow != col){
            for(int j = 0; j < 2 * cols; j++){
                Complex temp = aug[col][j];
                aug[col][j] = aug[pivotRow][j];
                aug[pivotRow][j] = temp;
            }
        }

        Complex pivot = aug[col][col];
        for(int j = 0; j < 2 * cols; j++) aug[col][j] = aug[col][j] / pivot;

        for(int row = 0; row < rows; row++){
            if(row == col) continue;
            Complex factor = aug[row][col];
            if(magnitude(factor) >= tolerance){
                for(int j = 0; j < 2 * cols; j++){
                    aug[row][j] = aug[row][j] - factor * aug[col][j];
                }
            }
        }
    }

    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++) result[i][j] = aug[i][j + cols];
    }
    return true;
}

// Matrix division: A / B = A * inverse(B), using Person 3's multiply function.
bool divide(const Complex A[100][100], int rowsA, int colsA,
            const Complex B[100][100], int rowsB, int colsB,
            Complex result[100][100]){
    if(rowsB != colsB || colsA != rowsB) return false;

    Complex inverseB[100][100];
    if(!inverse(B, rowsB, colsB, inverseB)) return false;
    return multiply(A, rowsA, colsA, inverseB, rowsB, colsB, result);
}
////////////////////person 5 End ////////////////////////////////////
int main(){
    string s;
    getline(cin, s);
    if(s.length() < 3){
        cout << "ERROR\n";
        return 0;
    }
    if(s[0] != '[' || s[s.length() - 1] != ']'){
        cout << "ERROR\n";
        return 0;
    }
    for(int i = 1; i < s.length() -1; i++){
        if(s[i] == '[' || s[i] == ']'){
            cout << "ERROR\n";
            return 0;
        }
    }
    string inner_part = s.substr(1, s.length() - 2);
    if(inner_part[0] == ';' || inner_part[inner_part.length() -1] == ';'){
        cout << "ERROR\n";
        return 0;
    }
    stringstream rowSplitter(inner_part);
    string row;
    Complex Matrix[100][100];
    int rowCount = 0;
    int expected_column_count = -1;
    while(getline(rowSplitter, row, ';')){
        if(rowCount >= 100){
            cout << "ERROR\n";
            return 0;
        }
        stringstream tokenSplitter(row);
        string token;
        int columnCount = 0;
        while (tokenSplitter >> token){
            if(columnCount >= 100){
                cout << "ERROR\n";
                return 0;
            }
            Complex value;
            if(!parse_Complex(token, value)){
                cout << "ERROR\n";
                return 0;
            }
            Matrix[rowCount][columnCount] = value;
            columnCount++;
        }
        if(columnCount == 0){
            cout << "ERROR\n";
            return 0;
        }
        if(expected_column_count == -1){
            expected_column_count = columnCount;
        }
        else if(columnCount != expected_column_count){
            cout << "ERROR\n";
            return 0;
        }
        rowCount++;
    }
    return 0;

}
/////////////////////////////////////////////////
