#include <stdio.h>

int main()
{
    // 1. Getting the memory address of a variable
    int age = 23;

    printf("Value of age:   %d\n", age);           // Outputs: 23
    printf("Address of age: %p\n\n", (void*)&age); // Outputs hex address (e.g., 0x7ffee4b2a8ac)


    // 2. Every variable gets its own unique address
    int x = 10;
    int y = 20;
    printf("Address of x:   %p\n", (void*)&x);
    printf("Address of y:   %p\n\n", (void*)&y);


    // 3. How array elements sit side-by-side in memory
    // Each 'int' takes 4 bytes, so each address increases by 4!
    int numbers[4] = {10, 20, 30, 40};

    printf("Array memory layout (4 bytes per int):\n");
    printf("Address of array (numbers): %p\n", (void*)numbers);
    for (int i = 0; i < 4; i++) {
        printf("   numbers[%d] = %d  ->  Address: %p\n", i, numbers[i], (void*)&numbers[i]);
    }

    return 0;
}
