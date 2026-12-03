#include <iostream>
using namespace std;

int main()
{
    // 1. Declaring boolean variables
    bool isCodingFun = true;
    bool isFishTasty = false;

    // By default, C++ prints booleans as 1 (true) or 0 (false)
    cout << "isCodingFun (default): " << isCodingFun << "\n"; // Outputs 1
    cout << "isFishTasty (default): " << isFishTasty << "\n"; // Outputs 0

    // Use boolalpha to print "true" and "false" as words
    cout << boolalpha;
    cout << "isCodingFun (boolalpha): " << isCodingFun << "\n"; // Outputs true
    cout << "isFishTasty (boolalpha): " << isFishTasty << "\n"; // Outputs false

    // 2. Boolean expressions (comparisons return true or false)
    int x = 10;
    int y = 9;
    cout << "Is x greater than y? " << (x > y) << "\n";   // Outputs true
    cout << "Is x equal to 15? " << (x == 15) << "\n";    // Outputs false

    return 0;
}
