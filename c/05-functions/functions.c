#include <stdio.h>

// ==========================================
// 1. FUNCTION PROTOTYPES (Declarations)
// ==========================================
// Declaring prototypes above main() lets you define the actual functions below main()
void sayHello(void);
void greetUser(const char name[], int age);
int addNumbers(int a, int b);
void doubleValue(int *num);
int sumArray(const int arr[], int size);


int main(void)
{
    // 2. Calling a simple void function (no inputs, no return value)
    sayHello();

    // 3. Calling a function with parameters (arguments)
    greetUser("Miles", 23);

    // 4. Calling a function that returns a value
    int result = addNumbers(15, 25);
    printf("Sum: %d\n\n", result);

    // 5. Pass by Pointer (allows a function to modify the original variable)
    int score = 50;
    doubleValue(&score); // Pass the memory address using '&'
    printf("Score after doubleValue(): %d\n\n", score); // Outputs 100

    // 6. Passing an Array to a function (always pass the array size too!)
    int numbers[] = {10, 20, 30, 40};
    int len = sizeof(numbers) / sizeof(numbers[0]);
    printf("Total array sum: %d\n", sumArray(numbers, len));

    return 0;
}


// ==========================================
// FUNCTION DEFINITIONS
// ==========================================

// 1. Void function (returns nothing)
void sayHello(void) {
    printf("Hello from a C function!\n\n");
}

// 2. Function with parameters
void greetUser(const char name[], int age) {
    printf("Name: %s | Age: %d\n\n", name, age);
}

// 3. Function with a return value
int addNumbers(int a, int b) {
    return a + b; // Sends the result back to whoever called it
}

// 4. Pass by Pointer (modifies the original variable in RAM)
void doubleValue(int *num) {
    *num = (*num) * 2; // Dereference '*' to change the value at that address
}

// 5. Array parameter (arrays decay to pointers, so 'size' must be passed separately)
int sumArray(const int arr[], int size) {
    int total = 0;
    for (int i = 0; i < size; i++) {
        total += arr[i];
    }
    return total;
}
