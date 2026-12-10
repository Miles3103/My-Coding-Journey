#include <stdio.h>
#include <stdlib.h>

int main(void){
    // Static Memory is memory wher size decided before the program runs.
    // also known  ass compile time memory allocation.
    int students[20];
    printf("size of students: %zu bytes\n", sizeof(students));
    printf("$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$\n");
    // Dynamic Memory, memory that allocate after the program running. run time memory
    int *ptr1 = malloc(sizeof(int));
    int *ptr2 = calloc(5, sizeof(int));

    printf("sizeof Dynamic memory\n");
    printf("size of integer: %zu\n", sizeof(*ptr1));
    printf("size of unteger: %zu\n", sizeof(*ptr2));
    free(ptr1);
    free(ptr2);


    return 0;
}