#include <stdio.h>
#include <stdlib.h>

void printArray(const int *arr, int count) {
    printf("[ ");
    for (int i = 0; i < count; i++) {
        printf("%d ", arr[i]);
    }
    printf("]\n");
}

int main() {
    // 1. Start with an initial allocation of 2 integers
    int capacity = 2;
    int *arr = (int *)malloc(capacity * sizeof(int));
    if (arr == NULL) {
        perror("Initial malloc failed");
        return 1;
    }

    arr[0] = 10;
    arr[1] = 20;
    printf("1. Initial (size 2):  ");
    printArray(arr, capacity);

    // 2. Grow the memory block to hold 5 integers
    int newCapacity = 5;
    // Always assign to a temporary pointer first in case realloc fails
    int *temp = (int *)realloc(arr, newCapacity * sizeof(int));
    if (temp == NULL) {
        perror("realloc failed while growing");
        free(arr); // Original block is untouched and must still be freed
        return 1;
    }
    arr = temp; // Safe to update the original pointer
    capacity = newCapacity;

    // Existing elements (10, 20) are preserved; initialize the new slots
    arr[2] = 30;
    arr[3] = 40;
    arr[4] = 50;
    printf("2. Expanded (size 5): ");
    printArray(arr, capacity);

    // 3. Shrink the memory block down to 3 integers
    int shrunkCapacity = 3;
    temp = (int *)realloc(arr, shrunkCapacity * sizeof(int));
    if (temp == NULL) {
        perror("realloc failed while shrinking");
        free(arr);
        return 1;
    }
    arr = temp;
    capacity = shrunkCapacity;

    // First 3 elements remain intact; elements beyond index 2 are released
    printf("3. Shrunk (size 3):   ");
    printArray(arr, capacity);

    // 4. Clean up
    free(arr);
    arr = NULL;

    return 0;
}