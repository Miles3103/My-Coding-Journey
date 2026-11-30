#include <stdio.h>

int main(void)
{
    char string[] = "Hello, World!";
    printf("%s\n", string);
    int len;
    int len = sizeof(string)/sizeof(string[0]);

    printf("%d\n",len);
}