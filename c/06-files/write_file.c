#include <stdio.h>

int main() {
    FILE *file = fopen("example.txt", "w");

    if (file == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    fprintf(file, "Hello, World!\n");
    fprintf(file, "Writing to a file in C.\n");

    printf("Data written successfully.\n");
    fclose(file);
    return 0;
}