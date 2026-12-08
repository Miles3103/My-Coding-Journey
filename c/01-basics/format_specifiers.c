#include <stdio.h>

int main(void)
{
    // Format specifiers are used with printf() to tell C how to print variables.

    // 1. Integer (%d) - stores whole numbers
    int num = 15;
    printf("Integer value: %d\n", num);

    // 2. Floating-point (%f) - stores numbers with decimals
    float myfloatNum = 15.55f;
    printf("Float value: %f\n", myfloatNum);

    // 3. Character (%c) - stores a single character inside single quotes
    char myLetter = 'A';
    printf("Character value: %c\n", myLetter);

    return 0;
}