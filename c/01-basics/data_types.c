#include <stdio.h>
#include <stdbool.h> // Header for boolean data type

int main(void)
{
    // 1. Integer - whole numbers
    int myNum = 12; 
    
    // 2. Float - single-precision decimal numbers
    float myFloating = 3.55f; 
    
    // 3. Character - a single character in single quotes
    char myLetter = 'A'; 
    
    // 4. Double - double-precision decimal numbers (more precise than float)
    double myDouble = 3.222; 

    // Output variables using their matching format specifiers
    printf("Integer: %d\n", myNum);
    printf("Float: %f\n", myFloating);
    printf("Character: %c\n", myLetter);
    printf("Double (3 decimal places): %.3lf\n", myDouble);

    return 0;
}