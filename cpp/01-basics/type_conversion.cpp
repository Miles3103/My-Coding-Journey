#include <iostream>
using namespace std;

int main()
{
    // 1. Implicit Conversion (Automatic)
    // Done automatically by the compiler when moving from a smaller to a larger type
    // Order: bool -> char -> int -> float -> double
    int myInt = 9;
    double myDouble = myInt; // Automatic conversion: int to double

    cout << "--- Implicit Conversion ---\n";
    cout << "myInt: " << myInt << "\n";       // Outputs 9
    cout << "myDouble: " << myDouble << "\n"; // Outputs 9 (stored as 9.0)

    // Caution: Implicit conversion from larger to smaller loses data!
    double price = 9.99;
    int wholePrice = price; // Compiler automatically cuts off the .99
    cout << "Truncated price: " << wholePrice << "\n"; // Outputs 9

    // 2. Explicit Conversion (Manual Type Casting)
    // Done manually by placing the target type in parentheses or using static_cast<>
    int sum = 5;
    int count = 2;

    cout << "\n--- Explicit Conversion ---\n";
    // Without casting: integer division drops the decimal
    cout << "Without cast (5 / 2): " << (sum / count) << "\n"; // Outputs 2

    // C-style cast: (double)
    double exactResult1 = (double)sum / count;
    cout << "C-style cast: " << exactResult1 << "\n"; // Outputs 2.5

    // Modern C++ cast: static_cast<double>() (Recommended best practice)
    double exactResult2 = static_cast<double>(sum) / count;
    cout << "static_cast: " << exactResult2 << "\n"; // Outputs 2.5

    return 0;
}
