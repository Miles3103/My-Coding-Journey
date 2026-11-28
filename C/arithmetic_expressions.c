#include <stdio.h>

// Arithmetics operators

int main(void)
{
    int a = 100;
    int b = 2;
    int c = 25;
    int d = 4;
    int result;

    printf("a = %i, b = %i, c = %i, d = %i\n", a, b, c, d);

    //subtraction
    result = a - b;
    printf("Subtraction: a - b = %i\n", result);
    //multiplication
    result = b * c;
    printf("Multiplaction: b * c = %i\n", result);
    //division
    result = a / c;
    printf("Division: a / c = %i\n", result);
    //precedence
    result = a + b * c;
    printf("Precedence: a + b * c = %i\n", result);

    return (0);
}