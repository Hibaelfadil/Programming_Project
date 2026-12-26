# Programming_Project
--> std::stod is safer than std::atof because it declares an error when the input is invalid eg a string of letters instead of numbers. std::atof just returns 0 and we can never tell if 0 is the required output or an imdication of an error

Lujane:
class complex created;
parsing functions created;
tests in the works;

Person 4 (Roaa):
- Implemented `isSquareMatrix` and `calculateDeterminant` for `Complex Matrix[100][100]` (supporting matrices up to 100x100) using Gaussian elimination with partial pivoting.
- Added standalone unit tests in `test_determinant.cpp` (with float values and no user input prompts) covering real, complex, singular, non-square, and 100x100 matrices.
- AI Usage: Used AI / GitHub Copilot to adapt the Gaussian elimination algorithm for `Complex` numbers, handle edge cases, and write unit test cases.