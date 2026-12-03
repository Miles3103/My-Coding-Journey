#include <stdio.h>
#include <unistd.h> // Required for the write() system call

/* ==========================================
   Program: C Basics All-in-One Showcase
   Description: Demonstrates variables, data types, 
   format specifiers, multiple print methods, 
   comments, and type conversion.
   ========================================== */
int main(void)
{
    // 1. Basic Data Types & Declarations
    int age = 22;
    float temperature = 36.6f;
    double precisePi = 3.1415926535;
    char grade = 'A';

    // 2. Different Output Methods
    printf("=== 1. OUTPUT METHODS ===\n");
    printf("printf: Age is %d, Temp is %.1f\n", age, temperature);
    puts("puts: Welcome to the C programming showcase!");
    write(1, "write: Low-level output stream active\n", 37);

    // 3. Data Types & Format Specifiers
    printf("\n=== 2. DATA TYPES & FORMAT SPECIFIERS ===\n");
    printf("Integer (%d): %d\n", sizeof(int), age);
    printf("Float (%f): %f\n", sizeof(float), temperature);
    printf("Character (%c): %c\n", sizeof(char), grade);
    printf("Double (%.5lf): %.5lf\n", sizeof(double), precisePi);

    // 4. Type Conversion (Implicit vs. Explicit)
    printf("\n=== 3. TYPE CONVERSION ===\n");
    
    // Implicit Conversion (Automatic integer division)
    float implicitResult = 9 / 2; 
    printf("Implicit (9 / 2): %f (drops decimal before converting)\n", implicitResult);

    // Explicit Conversion (Manual Casting)
    float explicitResult = (float)9 / 2;
    printf("Explicit casting ((float)9 / 2): %.1f (accurate decimal division)\n", explicitResult);

    return 0; // End of program
}