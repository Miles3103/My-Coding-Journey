#include <stdio.h>

int main() {
    FILE *file = fopen("example.txt", "r");
    char buffer[256];

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("%s", buffer);
    }

    fclose(file);
    return 0;
}