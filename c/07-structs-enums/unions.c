#include <stdio.h>
#include <string.h>

// 1. Define a union
// Total memory allocated = size of the largest member (char str[20] -> 20 bytes)
union Data {
    int i;
    float f;
    char str[20];
};

int main() {
    union Data data;

    // Show how much memory the union uses
    printf("Memory size of union Data: %zu bytes\n\n", sizeof(data));

    // 2. Store and read an integer
    data.i = 42;
    printf("data.i = %d\n", data.i);

    // 3. Store and read a float (this overwrites data.i!)
    data.f = 98.6;
    printf("data.f = %.2f\n", data.f);

    // 4. Store and read a string (this overwrites data.f!)
    strcpy(data.str, "Hello C");
    printf("data.str = %s\n\n", data.str);

    // 5. Demonstrate memory overwriting:
    // Reading data.i now produces garbage because data.str occupies that memory
    printf("After setting str, corrupted data.i = %d\n", data.i);

    return 0;
}