#include <iostream>
#include <string>
using namespace std;

int main()
{
    // 1. Single-word input with cin >>
    // Note: cin stops reading as soon as it hits a space, tab, or Enter
    string firstName;
    cout << "Enter your first name (single word): ";
    cin >> firstName;
    cout << "Hello, " << firstName << "!\n\n";

    // 2. Full-line input (including spaces) with getline()
    // IMPORTANT: If you used 'cin >>' earlier, a leftover '\n' (Enter key) sits in the buffer.
    // Use cin.ignore() to clear it before calling getline(), or getline() will skip input!
    cin.ignore(); 

    string fullName;
    cout << "Enter your full name (with spaces): ";
    getline(cin, fullName);
    cout << "Full name recorded: " << fullName << "\n";

    return 0;
}
