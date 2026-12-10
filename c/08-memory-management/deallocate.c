#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct that owns its own dynamically allocated member
typedef struct {
    char *title;
    int pages;
} Book;

// Helper function to safely free a pointer and set it to NULL
void safeFree(void **ptr) {
    if (ptr != NULL && *ptr != NULL) {
        free(*ptr);
        *ptr = NULL; // Eliminates dangling pointer automatically
    }
}

int main() {
    // 1. Standard deallocation and preventing dangling pointers
    int *numbers = (int *)malloc(3 * sizeof(int));
    if (numbers == NULL) return 1;

    numbers[0] = 10;
    printf("1. Before free: %d (Address: %p)\n", numbers[0], (void *)numbers);

    free(numbers);    // Release memory back to OS
    numbers = NULL;   // Crucial: prevents accidental use-after-free or double-free
    printf("   After free:  Pointer is %p\n\n", (void *)numbers);

    // Calling free(NULL) is completely safe in C (it does nothing)
    free(numbers);

    // 2. Deep deallocation of nested heap memory (inner members first, outer struct last)
    Book *b = (Book *)malloc(sizeof(Book));
    if (b == NULL) return 1;

    b->title = (char *)malloc(20 * sizeof(char));
    if (b->title == NULL) {
        free(b);
        return 1;
    }
    strcpy(b->title, "C Programming");
    b->pages = 272;

    printf("2. Book: %s (%d pages)\n", b->title, b->pages);

    // Deallocate inside-out!
    free(b->title);   // Step A: Free inner pointer first
    b->title = NULL;
    free(b);          // Step B: Free outer struct second
    b = NULL;
    printf("   Book and inner title deallocated safely.\n\n");

    // 3. Deallocating a 2D dynamic array (rows first, array of pointers last)
    int rows = 2, cols = 3;
    int **matrix = (int **)malloc(rows * sizeof(int *));
    for (int i = 0; i < rows; i++) {
        matrix[i] = (int *)calloc(cols, sizeof(int));
    }

    // Free each row, then the top-level pointer array
    for (int i = 0; i < rows; i++) {
        safeFree((void **)&matrix[i]);
    }
    safeFree((void **)&matrix);
    printf("3. 2D matrix deallocated cleanly.\n");

    return 0;
}