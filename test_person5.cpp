#define main code_main
#include "Code.cpp"
#undef main

bool near(const Complex& a, const Complex& b){
    float tolerance = 1e-5f;
    return abs(a.getReal() - b.getReal()) <= tolerance
        && abs(a.getImaginary() - b.getImaginary()) <= tolerance;
}

bool test_inverse(){
    Complex identity[100][100];
    for(int i = 0; i < 2; i++){
        for(int j = 0; j < 2; j++){
            identity[i][j] = (i == j) ? Complex(1, 0) : Complex(0, 0);
        }
    }

    Complex A[100][100];
    A[0][0] = Complex(4, 0); A[0][1] = Complex(7, 0);
    A[1][0] = Complex(2, 0); A[1][1] = Complex(6, 0);

    Complex result[100][100];
    if(!inverse(A, 2, 2, result)) return false;

    Complex expected[100][100];
    expected[0][0] = Complex(0.6f, 0); expected[0][1] = Complex(-0.7f, 0);
    expected[1][0] = Complex(-0.2f, 0); expected[1][1] = Complex(0.4f, 0);

    for(int i = 0; i < 2; i++){
        for(int j = 0; j < 2; j++){
            if(!near(result[i][j], expected[i][j])) return false;
        }
    }

    Complex complexA[100][100];
    complexA[0][0] = Complex(0, 1); complexA[0][1] = Complex(1, 0);
    complexA[1][0] = Complex(0, 0); complexA[1][1] = Complex(0, 1);

    if(!inverse(complexA, 2, 2, result)) return false;

    Complex complexExpected[100][100];
    complexExpected[0][0] = Complex(0, -1); complexExpected[0][1] = Complex(1, 0);
    complexExpected[1][0] = Complex(0, 0); complexExpected[1][1] = Complex(0, -1);

    for(int i = 0; i < 2; i++){
        for(int j = 0; j < 2; j++){
            if(!near(result[i][j], complexExpected[i][j])) return false;
        }
    }

    if(inverse(A, 2, 3, result)) return false;

    Complex singular[100][100];
    singular[0][0] = Complex(1, 0); singular[0][1] = Complex(2, 0);
    singular[1][0] = Complex(2, 0); singular[1][1] = Complex(4, 0);
    if(inverse(singular, 2, 2, result)) return false;

    return true;
}

bool test_divide(){
    Complex numerator[100][100];
    numerator[0][0] = Complex(1, 1); numerator[0][1] = Complex(2, 0);
    numerator[1][0] = Complex(3, -1); numerator[1][1] = Complex(4, 1);

    Complex denominator[100][100];
    denominator[0][0] = Complex(0, 1); denominator[0][1] = Complex(0, 0);
    denominator[1][0] = Complex(0, 0); denominator[1][1] = Complex(0, 1);

    Complex result[100][100];
    if(!divide(numerator, 2, 2, denominator, 2, 2, result)) return false;

    Complex expected[100][100];
    expected[0][0] = Complex(1, -1); expected[0][1] = Complex(0, -2);
    expected[1][0] = Complex(-1, -3); expected[1][1] = Complex(1, -4);

    for(int i = 0; i < 2; i++){
        for(int j = 0; j < 2; j++){
            if(!near(result[i][j], expected[i][j])) return false;
        }
    }

    Complex rectangular[100][100];
    rectangular[0][0] = Complex(1, 0); rectangular[0][1] = Complex(2, 0);
    rectangular[1][0] = Complex(3, 0); rectangular[1][1] = Complex(0, 0);
    if(divide(numerator, 2, 2, rectangular, 2, 3, result)) return false;

    Complex singular[100][100];
    singular[0][0] = Complex(1, 0); singular[0][1] = Complex(2, 0);
    singular[1][0] = Complex(2, 0); singular[1][1] = Complex(4, 0);
    if(divide(numerator, 2, 2, singular, 2, 2, result)) return false;

    return true;
}

int main(){
    bool inversePassed = test_inverse();
    bool dividePassed = test_divide();

    cout << "Inverse tests: " << (inversePassed ? "PASS" : "FAIL") << '\n';
    cout << "Divide tests: " << (dividePassed ? "PASS" : "FAIL") << '\n';

    return (inversePassed && dividePassed) ? 0 : 1;
}
