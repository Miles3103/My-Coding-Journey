#include <iostream>
#include <string> // Required for string
using namespace std;

int main()
{
    // 1. Declaring and printing a string
    string greeting = "Hello";
    cout << greeting << "\n";

    // 2. Concatenation (combining strings with + or append)
    string firstName = "John";
    string lastName = "Doe";
    string fullName = firstName + " " + lastName;
    cout << "Full name: " << fullName << "\n";

    // 3. String length
    cout << "Length of fullName: " << fullName.length() << "\n"; // Outputs 8 (includes space)

    // 4. Accessing & modifying individual characters (0-indexed)
    cout << "First letter: " << fullName[0] << "\n"; // Outputs 'J'
    fullName[0] = 'R'; // Changes "John Doe" to "Rohn Doe"
    cout << "Modified name: " << fullName << "\n";

    // 5. Taking multi-word user input
    // Note: cin >> stops at the first space; use getline() for full sentences
    string userFullName;
    cout << "Enter your full name: ";
    getline(cin, userFullName);
    cout << "Welcome, " << userFullName << "!\n";

    return 0;
}
