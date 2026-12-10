#include <stdio.h>
#include <stdlib.h>

void printArray(const int *arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int n = 3;

    // 1. malloc(): Allocates raw, uninitialized memory (contains garbage values)
    int *mArr = (int *)malloc(n * sizeof(int));
    if (mArr == NULL) {
        perror("malloc failed");
        return 1;
    }
    for (int i = 0; i < n; i++) {
        mArr[i] = (i + 1) * 10; // Assign 10, 20, 30
    }
    printf("1. malloc array:  ");
    printArray(mArr, n);

    // 2. calloc(): Allocates memory AND initializes all bytes to zero
    int *cArr = (int *)calloc(n, sizeof(int));
    if (cArr == NULL) {
        perror("calloc failed");
        free(mArr); // Clean up previously allocated memory before exiting
        return 1;
    }
    printf("2. calloc array:  ");
    printArray(cArr, n); // Prints: 0 0 0

    // 3. realloc(): Resizes an existing allocated block (expanding from 3 to 5 ints)
    int newSize = 5;
    int *temp = (int *)realloc(mArr, newSize * sizeof(int));
    if (temp == NULL) {
        perror("realloc failed");
        free(mArr); // Original pointer is still valid if realloc fails
        free(cArr);
        return 1;
    }
    mArr = temp; // Update pointer to the resized block
    mArr[3] = 40;
    mArr[4] = 50;

    printf("3. realloc array: ");
    printArray(mArr, newSize);

    // 4. free(): Release all heap memory back to the OS
    free(mArr);
    free(cArr);
    mArr = NULL; // Prevent dangling pointers
    cArr = NULL;

    return 0;
}