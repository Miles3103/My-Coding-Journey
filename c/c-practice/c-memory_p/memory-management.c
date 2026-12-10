#include <stdio.h>

int main(void){
    int myInt;
    float myFloat;
    double myDouble;
    char myChar;

    printf("size of integer: %zu\n", sizeof(myInt));
    printf("size of float:   %zu\n", sizeof(myFloat));
    printf("size of double:  %zu\n", sizeof(myDouble));
    printf("size of char:    %zu\n", sizeof(myChar));

    return 0;
}