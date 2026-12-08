#include <stdio.h>
#include <math.h>   // Required for sqrt, pow, ceil, floor, round, fabs, sin, cos, log
#include <stdlib.h> // Required for abs() on integers

int main(void)
{
    // 1. Square Root & Powers (return double)
    printf("--- Powers & Roots ---\n");
    printf("sqrt(16):     %.2f\n", sqrt(16));     // 4.00 (square root)
    printf("cbrt(27):     %.2f\n", cbrt(27));     // 3.00 (cube root)
    printf("pow(2, 3):    %.2f\n\n", pow(2, 3));  // 8.00 (2 raised to the power of 3)

    // 2. Rounding Functions (return double)
    printf("--- Rounding ---\n");
    printf("ceil(4.2):    %.1f\n", ceil(4.2));    // 5.0 (always rounds UP)
    printf("floor(4.9):   %.1f\n", floor(4.9));   // 4.0 (always rounds DOWN)
    printf("round(4.5):   %.1f\n\n", round(4.5)); // 5.0 (rounds to nearest integer)

    // 3. Absolute Value (distance from 0)
    printf("--- Absolute Value ---\n");
    printf("abs(-15):     %d\n", abs(-15));       // 15 (for integers, from <stdlib.h>)
    printf("fabs(-7.5):   %.1f\n\n", fabs(-7.5)); // 7.5 (for decimals/doubles, from <math.h>)

    // 4. Trigonometry & Logarithms (angles are in RADIANS, not degrees!)
    printf("--- Trig & Logs ---\n");
    printf("sin(0):       %.2f\n", sin(0));       // 0.00
    printf("cos(0):       %.2f\n", cos(0));       // 1.00
    printf("log10(100):   %.2f\n", log10(100));   // 2.00 (base-10 logarithm)

    return 0;
}
