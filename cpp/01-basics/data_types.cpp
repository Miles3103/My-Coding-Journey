#include <iostream>
#include <string>
using namespace std;

int main() // Fixed typo: amin -> main
{
    // C++ data types
    int myNum = 5;               // Integer (whole number)
    float myFloatNum = 5.99f;    // Floating point number ('f' avoids double-to-float warning)
    double myDoubleNum = 9.98;   // Floating point number
    char myLetter = 'D';         // Character
    bool myBoolean = true;       // Boolean
    string myText = "Hello";     // String

    // Optional: Print the values to the console
    cout << "int: " << myNum << "\n";
    cout << "float: " << myFloatNum << "\n";
    cout << "double: " << myDoubleNum << "\n";
    cout << "char: " << myLetter << "\n";
    cout << "bool: " << myBoolean << "\n";
    cout << "string: " << myText << "\n";

    return 0;
}
