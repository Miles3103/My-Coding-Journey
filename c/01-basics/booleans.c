#include <stdio.h>
#include <stdbool.h> // Required to use 'bool', 'true', and 'false'

int main(void)
{
    // Declaring boolean variables
    bool isCodingFun = true;
    bool isFishFly = false;

    // Printing booleans using the integer format specifier (%d)
    // C prints 'true' as 1 and 'false' as 0
    printf("Is coding fun? %d\n", isCodingFun); // Outputs: 1
    printf("Do fish fly? %d\n", isFishFly);     // Outputs: 0

    // Using booleans in an if-else decision
    if (isCodingFun) {
        printf("Keep up the great work learning C!\n");
    }

    return 0;
}