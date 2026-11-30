#include <stdio.h>

int main() {
  char fruits[3][10] = {"Apple", "Banana", "Cherry"};
  int count = sizeof(fruits) / sizeof(fruits[0]);
  int i;

  printf("Number of strings: %d\n", count);

  for (i = 0; i < count; i++) {
    printf("%s\n", fruits[i]);
  }
  printf("###################\n");
  return 0;
}