#include <stdio.h>

int main()
{
    // 1. break: Stops the loop completely when i == 4
    printf("--- break example ---\n");
    for (int i = 1; i <= 6; i++) {
        if (i == 4) {
            break; // Exits the loop immediately; 4, 5, and 6 never run
        }
        printf("%d ", i); // Prints: 1 2 3
    }
    printf("\n\n");

    // 2. continue: Skips ONLY the iteration where i == 4
    printf("--- continue example ---\n");
    for (int i = 1; i <= 6; i++) {
        if (i == 4) {
            continue; // Skips printf for 4, then moves on to i = 5
        }
        printf("%d ", i); // Prints: 1 2 3 5 6
    }
    printf("\n\n");

    // 3. Careful with continue inside a while loop!
    printf("--- continue in while loop ---\n");
    int count = 0;
    while (count < 5) {
        count++; // Always increment BEFORE continue, or you create an infinite loop!
        if (count == 3) {
            continue; // Skips printing 3
        }
        printf("%d ", count); // Prints: 1 2 4 5
    }
    printf("\n");

    return 0;
}
