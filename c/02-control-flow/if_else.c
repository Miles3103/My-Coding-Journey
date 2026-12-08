#include <stdio.h>

int main() {
    int score = 78;

    // 1. Standard if / else if / else
    if (score >= 90) {
        printf("Grade: A\n");
    } 
    else if (score >= 75) {
        printf("Grade: B\n"); // This block runs (78 >= 75)
    } 
    else if (score >= 60) {
        printf("Grade: C\n");
    } 
    else {
        printf("Grade: F\n");
    }

    // 2. Short-hand if...else (Ternary Operator)
    // Syntax: (condition) ? value_if_true : value_if_false;
    int age = 20;
    (age >= 18) ? printf("Adult\n") : printf("Minor\n");

    return 0;
}
