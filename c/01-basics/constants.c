#include <stdio.h>

int main(void)
{
    const int MINUTES_PER_HOUR = 60;
    // MINUTES_PER_HOUR = 30; // Error! You cannot change a const variable.

    printf("There are %d minutes in an hour.\n", MINUTES_PER_HOUR);

    return 0;
}