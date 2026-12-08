#include <stdio.h>

// ==========================================
// 1. FUNCTION PROTOTYPES WITH PARAMETERS
// ==========================================
// 'name' and 'age' are PARAMETERS (placeholders)
void greetUser(const char name[], int age);

// Multiple parameters must each have their own data type
int calculateArea(int width, int height);

// Pass by Value (gets a copy - does NOT change the original variable)
void tryToChange(int num);

// Pass by Pointer (gets the memory address - DOES change the original variable)
void reallyChange(int *num);

// Array parameter (always pass the array's length as a second parameter)
void printArray(const int arr[], int size);


int main(void)
{
    // "Miles" and 23 are ARGUMENTS (the actual values passed into the parameters)
    greetUser("Miles", 23);

    int area = calculateArea(5, 10);
    printf("Area: %d\n\n", area); // 50

    // Pass by Value vs. Pass by Pointer
    int x = 10;
    tryToChange(x);
    printf("After tryToChange(x):   %d (unchanged)\n", x); // Still 10

    reallyChange(&x);
    printf("After reallyChange(&x): %d (modified!)\n\n", x); // Now 99

    // Passing an Array
    int scores[] = {85, 90, 95};
    int len = sizeof(scores) / sizeof(scores[0]);
    printArray(scores, len);

    return 0;
}


// ==========================================
// FUNCTION DEFINITIONS
// ==========================================
void greetUser(const char name[], int age) {
    printf("Hello %s, you are %d years old.\n\n", name, age);
}

int calculateArea(int width, int height) {
    return width * height;
}

void tryToChange(int num) {
    num = 99; // Only modifies the local copy inside this function
}

void reallyChange(int *num) {
    *num = 99; // Modifies the original variable in main() using its address
}

void printArray(const int arr[], int size) {
    printf("Scores: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}
