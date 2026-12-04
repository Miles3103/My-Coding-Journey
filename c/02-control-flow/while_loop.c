#include <stdio.h>

int main()
{
    // 1. Standard while loop (checks condition BEFORE running)
    int i = 1;
    while (i <= 5) {
        printf("Count: %d\n", i);
        i++; // CRITICAL: Update the counter so the loop eventually stops!
    }

    // 2. do-while loop (runs code ONCE first, then checks condition)
    // Great for user menus or prompts where you must ask at least once
    int number;
    do {
        printf("Enter a positive number: ");
        scanf("%d", &number);
    } while (number <= 0); // Note the semicolon ';' at the end!

    printf("Valid number entered: %d\n", number);

    return 0;
}
