#include <stdio.h>

char *strcpy(char *dest, const char *src);

struct myStructure {
    int myNum;
    char myLetter;
};

int main(void)
{
    // Allocate memory for s1
    struct myStructure s1, s2;
    // Assing values to members inside s1
    s1.myNum = 23;
    s1.myLetter = 'I';
    s2.myNum = 12;
    s2.myLetter = 'S';
    char letter = 'P';
    s2.myLetter = letter;
    struct myStructure s3 = {15, 'O'};
    //strcpy(&s1.myLetter, letter);

    printf("myStructure: \n");
    printf("Structure members in s1: myNum \'%d\' : myLetter \'%c\' \n", s1.myNum, s1.myLetter);
    printf("Structure members in s2: myNum \'%d\' : myLetter \'%c\' \n", s2.myNum, s2.myLetter);
    printf("Structure members in s3: myNum \'%d\' : myLetter \'%c\' \n", s3.myNum, s3.myLetter);
    return 0;
}

char *strcpy(char *dest, const char *src){
    char *start = dest;

    while (*src != '\0'){
        *dest = *src;
        dest++;
        src++;
    }
    *dest = '\0';

    return start;
    
}