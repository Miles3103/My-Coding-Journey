#include <stdio.h>

int main(void)
{
    //counting until 1000
    int sumAll;

    for (int i = 0; i <= 1000; i++)
    {
        printf(", %i", i);
        sumAll += i;
    }
    printf("\n");
    printf("Sum all = %i\n", sumAll);

    sumAll = 1000 * (1000 + 1)/2;
    printf("%i\n", sumAll);

    return (0);
}