#include <stdio.h>

int main(void)
{
    int n, tringNum;

    printf("Table of Triangular numbers\n\n");
    printf(" n      sum from 1 to n\n");
    printf("---     ---------------\n");
    
    tringNum = 0;

    for (n = 1; n <= 12; ++n)
    {
        tringNum += n;
        printf(" %i           %i\n", n, tringNum);
    }
        printf("---     ---------------\n");


    return (0);
}