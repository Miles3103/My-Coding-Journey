#include <stdio.h>

int main(void)
{
     int age = 24;
    int *p = &age; //pinter
    printf("%p\n", p + 1);
}