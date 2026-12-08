#include <stdio.h>

int main()
{
    // 1. Standard for loop: count from 1 to 5
    // Syntax: for (initialization; condition; update)
    for (int i = 1; i <= 5; i++) {
        printf("Count: %d\n", i);
    }

    printf("\n");

    // 2. Counting backwards: 5 down to 1
    for (int i = 5; i >= 1; i--) {
        printf("Countdown: %d\n", i);
    }

    printf("\n");

    // 3. Stepping by 2: even numbers from 0 to 10
    for (int i = 0; i <= 10; i += 2) {
        printf("Even: %d\n", i);
    }

    return 0;
}
