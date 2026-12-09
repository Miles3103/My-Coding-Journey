#include <stdio.h>
#include <string.h>

// 1. Define a nested structure
struct Date {
    int day;
    int month;
    int year;
};

// 2. Define the main structure
struct Student {
    int id;
    char name[50];
    float gpa;
    struct Date enrollmentDate; // Nested struct member
};

// Function taking a pointer to a structure
void printStudent(const struct Student *s) {
    printf("ID: %d\n", s->id); // Use arrow operator (->) with pointers
    printf("Name: %s\n", s->name);
    printf("GPA: %.2f\n", s->gpa);
    printf("Enrolled: %02d/%02d/%d\n\n", 
           s->enrollmentDate.day, 
           s->enrollmentDate.month, 
           s->enrollmentDate.year);
}

int main() {
    // 3. Declare and initialize at the same time
    struct Student s1 = {101, "Alice Smith", 3.85, {15, 9, 2025}};

    // 4. Declare first, then assign values using the dot operator (.)
    struct Student s2;
    s2.id = 102;
    strcpy(s2.name, "Bob Jones"); // Strings must use strcpy()
    s2.gpa = 3.40;
    s2.enrollmentDate.day = 20;
    s2.enrollmentDate.month = 1;
    s2.enrollmentDate.year = 2026;

    // 5. Modify an existing member
    s1.gpa = 3.92;

    // 6. Pass structure addresses to a function
    printStudent(&s1);
    printStudent(&s2);

    return 0;
}