#include <iostream>
using namespace std;

int main()
{
    // 1. Arithmetic Operators (math calculations)
    int a = 10, b = 3;
    cout << "--- Arithmetic ---\n";
    cout << "Addition (a + b): " << (a + b) << "\n";       // 13
    cout << "Subtraction (a - b): " << (a - b) << "\n";    // 7
    cout << "Multiplication (a * b): " << (a * b) << "\n"; // 30
    cout << "Division (a / b): " << (a / b) << "\n";       // 3 (integer division drops remainder)
    cout << "Modulus (a % b): " << (a % b) << "\n";        // 1 (remainder of 10 / 3)

    // Increment & Decrement
    int count = 5;
    count++; // Increases by 1 -> 6
    count--; // Decreases by 1 -> 5

    // 2. Assignment Operators (assigning & updating values)
    cout << "\n--- Assignment ---\n";
    int x = 10;
    x += 5;  // Same as x = x + 5 -> 15
    x -= 3;  // Same as x = x - 3 -> 12
    x *= 2;  // Same as x = x * 2 -> 24
    x /= 4;  // Same as x = x / 4 -> 6
    cout << "Final value of x: " << x << "\n";

    // 3. Comparison Operators (return true [1] or false)
    cout << "\n--- Comparison ---\n";
    cout << boolalpha; // Print true/false instead of 1/0
    cout << "10 == 3: " << (a == b) << "\n"; // Equal to -> false
    cout << "10 != 3: " << (a != b) << "\n"; // Not equal -> true
    cout << "10 > 3:  " << (a > b) << "\n";  // Greater than -> true
    cout << "10 <= 3: " << (a <= b) << "\n"; // Less than or equal -> false

    // 4. Logical Operators (combining boolean conditions)
    cout << "\n--- Logical ---\n";
    bool isAdult = true;
    bool hasTicket = false;
    cout << "AND (&&): " << (isAdult && hasTicket) << "\n"; // true only if BOTH are true -> false
    cout << "OR (||):  " << (isAdult || hasTicket) << "\n"; // true if AT LEAST ONE is true -> true
    cout << "NOT (!):  " << (!hasTicket) << "\n";           // Reverses true/false -> true

    return 0;
}
