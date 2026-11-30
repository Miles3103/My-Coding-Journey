#include <stdio.h>

int main(void)
{
    printf("Array of 5 elements");
    int arr[5];
    int arr2D[4][4];
    int len = sizeof(arr)/sizeof(arr[0]);
    int rows = sizeof(arr2D)/sizeof(arr2D[0]);
    int cols = sizeof(arr2D[0])/ sizeof(arr2D[0][0]);

    for (int i = 0; i < len; i++)
    {
        arr[i] = i;
    }
    printf("\n");
     for (int i = 0; i < len; i++)
    {
        printf(" %d", arr[i]);
    }
    printf("\n");


    printf("2D Array\n");
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            arr2D[i][j] = (i * cols) + j + 1; // you can use counter variable 
        }
    }
    printf("\n");
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            printf(" %d", arr2D[i][j]);
        }
        printf("\n");
    }
    
}