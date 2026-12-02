#include <stdio.h>

int sum(int k) {
    if (k > 0) {
        return k + sum(k - 1);
    }
    return 0;
}

int main(void) {
    printf("Sum of 1 to 10 = %d\n", sum(10));
    return 0;
}
