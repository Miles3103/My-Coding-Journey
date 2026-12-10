#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int *ptr = calloc(4, sizeof(*ptr));
    if (ptr == NULL) return 1;

    *ptr = 2;
    ptr[1] = 4;
    ptr[2] = 6;

    printf("%d\n", *ptr);
    printf("%d %d %d\n", ptr[1], ptr[2], ptr[3]); // Safely prints 0 because of calloc

    printf("##########################################\n");

    int *ptr1 = malloc(sizeof(*ptr1));
    if (ptr1 == NULL) {
        free(ptr);
        return 1;
    }

    char *ptr2 = (char*)ptr1;
    ptr1[0] = 1684234849; // 0x64636261 -> 'a', 'b', 'c', 'd' on little-endian systems
    printf("%d is %c %c %c %c\n", *ptr1, ptr2[0], ptr2[1], ptr2[2], ptr2[3]);

    free(ptr);
    ptr = NULL;

    free(ptr1);
    ptr1 = NULL;
    ptr2 = NULL; // Do NOT call free(ptr2) — it points to the same block as ptr1

    return 0;
}