#include <stdio.h>

int main() {
    int age = 25;       // Standard integer variable
    int *ptr = &age;    // Pointer storing the memory address of 'age'

    printf("Value of age: %d\n", age);        // Outputs: 25
    printf("Memory address: %p\n", ptr);      // Outputs: e.g., 0x7ffee4b2a8ac
    printf("Value via pointer: %d\n", *ptr);  // Dereferencing outputs: 25

    *ptr = 30;          // Modifies 'age' indirectly through the pointer
    printf("New value of age: %d\n", age);    // Outputs: 30

    return 0;
}
