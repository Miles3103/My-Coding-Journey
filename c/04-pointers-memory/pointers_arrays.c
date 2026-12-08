#include <stdio.h>

int main()
{
    // ==========================================
    // 1. POINTERS (Declaring, Referencing, Dereferencing)
    // ==========================================
    // A pointer is a variable that stores the memory address of another variable.
    int age = 23;
    int *ptr = &age; // '*' declares a pointer; '&' gets the memory address of 'age'

    printf("1. Pointers:\n");
    printf("   Value of age:            %d\n", age);           // 23
    printf("   Address of age (&age):   %p\n", (void*)&age);   // e.g., 0x7ff...
    printf("   Pointer holds (ptr):     %p\n", (void*)ptr);    // Same address as &age
    printf("   Value via pointer (*ptr): %d\n", *ptr);         // Dereferencing (*): gets 23

    // Modifying the original variable through the pointer
    *ptr = 30;
    printf("   New age after *ptr = 30: %d\n\n", age);         // age is now 30!


    // ==========================================
    // 2. POINTERS & ARRAYS
    // ==========================================
    // In C, an array's name acts as a pointer to its very first element (&nums[0]).
    int nums[4] = {10, 20, 30, 40};
    int *arrPtr = nums; // No '&' needed because 'nums' is already an address

    printf("2. Pointers & Arrays:\n");
    printf("   First element (*nums):       %d\n", *nums);         // 10
    printf("   Second element (*(nums + 1)): %d\n", *(nums + 1));  // 20
    printf("   Using arrPtr[2]:             %d\n\n", arrPtr[2]);   // 30


    // ==========================================
    // 3. POINTER ARITHMETIC
    // ==========================================
    // Adding +1 to an int* moves forward by 4 bytes (the size of one int), not 1 byte!
    int *p = nums; // Points to nums[0] (10)

    printf("3. Pointer Arithmetic:\n");
    for (int i = 0; i < 4; i++) {
        printf("   Address: %p  ->  Value: %d\n", (void*)p, *p);
        p++; // Advances pointer to the next integer in memory
    }
    printf("\n");


    // ==========================================
    // 4. POINTER TO POINTER (Double Pointer: **)
    // ==========================================
    // Stores the memory address of another pointer.
    int score = 100;
    int *p1 = &score;   // p1 points to score
    int **p2 = &p1;     // p2 points to p1

    printf("4. Pointer to Pointer:\n");
    printf("   score:   %d\n", score); // 100
    printf("   *p1:     %d\n", *p1);   // 100 (follows 1 pointer)
    printf("   **p2:    %d\n", **p2);  // 100 (follows 2 pointers: p2 -> p1 -> score)

    **p2 = 200; // Changes 'score' through double pointer
    printf("   Updated score via **p2: %d\n", score);

    return 0;
}
