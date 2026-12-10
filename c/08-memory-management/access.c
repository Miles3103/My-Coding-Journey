#include <stdio.h>
#include <stdlib.h>

int main() {
    // 1. Direct memory access via a standard variable (Stack memory)
    int score = 10;
    printf("--- 1. Direct Variable Access ---\n");
    printf("Value of score:   %d\n", score);
    printf("Address of score: %p\n\n", (void*)&score);

    // 2. Indirect memory access via a pointer
    int *ptr = &score; // '&' gets the memory address of score
    printf("--- 2. Pointer Access ---\n");
    printf("Pointer stores address: %p\n", (void*)ptr);
    printf("Value via dereference:  %d\n", *ptr); // '*' reads value at address

    // Modify the original variable's memory through the pointer
    *ptr = 25;
    printf("New value of score:     %d\n\n", score);

    // 3. Contiguous memory access via array & pointer arithmetic
    int numbers[3] = {100, 200, 300};
    int *arrPtr = numbers; // Array name decays to address of first element
    printf("--- 3. Array & Pointer Arithmetic ---\n");
    for (int i = 0; i < 3; i++) {
        // *(arrPtr + i) steps forward by i * sizeof(int) bytes
        printf("Element %d | Address: %p | Value: %d\n", 
               i, (void*)(arrPtr + i), *(arrPtr + i));
    }
    printf("\n");

    // 4. Dynamic memory access on the Heap (malloc / free)
    printf("--- 4. Dynamic Heap Memory ---\n");
    int *heapArr = (int*)malloc(2 * sizeof(int)); // Allocate memory for 2 ints
    if (heapArr == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    heapArr[0] = 500;       // Array-style access
    *(heapArr + 1) = 600;   // Pointer-style access
    printf("Heap values: %d, %d\n", heapArr[0], heapArr[1]);

    // Always release dynamic memory and nullify the pointer
    free(heapArr);
    heapArr = NULL;

    return 0;
}