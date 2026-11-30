#include <stdio.h>

void    welcome(char name[])
{
    printf("Welcome user %s\n", name);
}

void    age(int age)
{
    printf("your age is %d\n", age);
}

/*return values*/
int  sum2(int num1, int num2)
{
    return num1 + num2;

}
/*Arrays as functions parameters*/
void    printArr(int arr[], int len)
{
    for (int i = 0; i < len; i++)
    {
        printf(" %d", arr[i]);
    }
    printf("\n");
}

/*pass by value*/
int addTen(int x) {
  return x = x + 10;
}

/*pass by reference*/
void    mult(int *x)
{
    *x = *x * 10;
}

int main(void)
{
    welcome("Miles");
    age(24);
    int result = sum2(1, 6);
    printf("sum 2 numbers = %d\n", result);
    int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 1212};
    int len = sizeof(arr)/sizeof(arr[0]);
    printArr(arr, len);

    printf("=============\n");
    int num = 4;
    
    mult(&num);
    printf("%d\n", addTen(num));
    printf("%d\n",num);

}

