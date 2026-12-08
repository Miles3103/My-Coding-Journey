#include <stdio.h>

int main(void)
{
    // Initial variables
    int a = 10;
    int b = 3;
    int x = 5;

    printf("=== 1. ARITHMETIC OPERATORS ===\n");
    printf("a + b = %d\n", a + b);       // Addition (13)
    printf("a - b = %d\n", a - b);       // Subtraction (7)
    printf("a * b = %d\n", a * b);       // Multiplication (30)
    printf("a / b = %d\n", a / b);       // Division (3)
    printf("a %% b = %d\n", a % b);     // Modulus / Remainder (1)

    printf("\n=== 2. ASSIGNMENT OPERATORS ===\n");
    printf("Initial x: %d\n", x);
    x += 3; // x = x + 3
    printf("After x += 3, x is: %d\n", x); // 8
    x *= 2; // x = x * 2
    printf("After x *= 2, x is: %d\n", x); // 16

    printf("\n=== 3. COMPARISON OPERATORS (Returns 1 for True, 0 for False) ===\n");
    printf("Is a == b? %d\n", (a == b)); // 0 (False)
    printf("Is a != b? %d\n", (a != b)); // 1 (True)
    printf("Is a > b?  %d\n", (a > b));  // 1 (True)
    printf("Is a < b?  %d\n", (a < b));  // 0 (False)

    printf("\n=== 4. LOGICAL OPERATORS ===\n");
    // (a > b) is True (1) AND (x > 10) is True (1) -> True (1)
    int and_result = (a > b) && (x > 10);
    printf("(a > b) && (x > 10) -> %d\n", and_result);

    // (a == b) is False (0) OR (x > 10) is True (1) -> True (1)
    int or_result = (a == b) || (x > 10);
    printf("(a == b) || (x > 10) -> %d\n", or_result);

    // NOT operator reverses the condition: (a > b) is True, so !true becomes False (0)
    int not_result = !(a > b);
    printf("!(a > b) -> %d\n", not_result);

    return 0;
}