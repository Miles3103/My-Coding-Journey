#include <stdio.h>

int main(void)
{
    FILE *fptr;
    //creating the file
    fptr = fopen("hello.txt", "w");
    //write to the file
    fprintf(fptr, "###########");
    //append some text to the file
    fprintf(fptr, "\nhello, miles");
    fclose(fptr);
    //read file 
    fptr = fopen("hello.txt", "r");
    char text[100];
    while(fgets(text, 100, fptr))
    {
        printf("%s", text);
    }
    fclose(fptr);

    return 0;
}