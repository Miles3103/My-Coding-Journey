#include <iostream>
#include <string>
using namespace std;

int main()
{
    // In C++ there are different types of variables:
    // int - stores whole numbers without decimals, such as 123, -123.
    // double - stores floating point numbers, with decimals, such as 199.99, -19.99.
    // char - stores single characters, such as 'a', 'B'.
    // string - stores text, such as "Hello, World".
    // bool - stores values with two states: true or false.

    // Declaring Variables
    int myNum = 13;

    // Output variables
    cout << "Hello World!" << endl;
    cout << myNum << endl;

    // Changing variables 
    myNum = 12;
    cout << myNum << endl;

    // Other types
    double myFloatNum = 6.44;
    char myLetter = 'I';
    string text = "Life is good";
    bool myBool = true;

    // Display Variables
    cout << "Integer: " << myNum << endl;
    cout << "Double: " << myFloatNum << endl;
    cout << "String: " << text << endl;
    cout << "Character: " << myLetter << endl;
    cout << "Bool: " << boolalpha << myBool << endl; // boolalpha prints "true" instead of "1"

    return 0;
}
