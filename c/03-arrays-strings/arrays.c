#include <stdio.h>

int main()
{
    // ==========================================
    // PART 1: 1D ARRAYS
    // ==========================================

    // 1. Declaring and initializing a 1D array
    int numbers[] = {10, 20, 30, 40, 50};

    // 2. Accessing elements (0-indexed: first element is at index 0)
    printf("First element: %d\n", numbers[0]);  // Outputs 10
    printf("Third element: %d\n", numbers[2]);  // Outputs 30

    // 3. Modifying an element
    numbers[1] = 25; // Changes 20 to 25
    printf("Updated second element: %d\n\n", numbers[1]); // Outputs 25

    // 4. Getting the number of elements (array length)
    // sizeof(numbers) = total bytes (5 ints * 4 bytes = 20)
    // sizeof(numbers[0]) = bytes of 1 element (4 bytes)
    int length = sizeof(numbers) / sizeof(numbers[0]);
    printf("1D Array length: %d\n\n", length); // Outputs 5

    // 5. Looping through all elements with a for loop
    printf("All 1D elements: ");
    for (int i = 0; i < length; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n\n");


    // ==========================================
    // PART 2: 2D ARRAYS (MATRICES)
    // ==========================================

    // 1. Declaring and initializing a 2D array (2 rows, 3 columns)
    // Note: Use int emptyMatrix[2][3] = {0}; for an empty zero-filled 2D array
    int matrix[2][3] = {
        {10, 20, 30},
        {40, 50, 60}
    };

    // 2. Accessing elements: matrix[row][column] (both are 0-indexed)
    printf("Row 0, Col 0: %d\n", matrix[0][0]); // Outputs 10
    printf("Row 1, Col 2: %d\n", matrix[1][2]); // Outputs 60

    // 3. Modifying an element
    matrix[0][1] = 99; // Changes 20 to 99
    printf("Updated Row 0, Col 1: %d\n\n", matrix[0][1]); // Outputs 99

    // 4. Getting rows, columns, and total elements
    int rows = sizeof(matrix) / sizeof(matrix[0]);          // 2
    int cols = sizeof(matrix[0]) / sizeof(matrix[0][0]);    // 3
    int total = sizeof(matrix) / sizeof(matrix[0][0]);      // 6
    printf("2D Dimensions: %d rows x %d cols (%d total)\n\n", rows, cols, total);

    // 5. Looping through a 2D array with nested for loops (always use <, never <=)
    printf("All 2D elements:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    return 0;
}