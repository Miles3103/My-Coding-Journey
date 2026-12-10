#include <stdio.h>

struct Student {
  char name[20];
  int age;
};

int main() {
  struct Student students[3] = {
    {"Liam", 20},
    {"Anja", 22},
    {"Jenny", 21}
  };
  for (int i = 0; i < 3; i++){
    printf("%s is %d years old\n", students[i].name, students[i].age);
  }
  int old = 0;

  for (int i = 0; i < 3; i++){
    if (students[i].age > students[old].age){
        old = i;
    }
  }
  printf("Old student: %s %d\n", students[old].name, students[old].age);

  return 0;
}