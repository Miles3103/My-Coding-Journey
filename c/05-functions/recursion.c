#include <stdio.h>
#include <string.h>

// ==========================================
// 1. RECURSION (A function calling itself)
// ==========================================
// Calculates factorial: 5! = 5 * 4 * 3 * 2 * 1 = 120
int factorial(int n) {
    // Base case: MUST have a stopping condition so it doesn't loop forever!
    if (n <= 1) {
        return 1;
    }
    // Recursive step: calls itself with a smaller problem
    return n * factorial(n - 1);
}


// ==========================================
// 2. STRUCTURES (struct)
// ==========================================
// Groups different data types (int, float, char[]) under one custom type name
struct Student {
    char name[30];
    int age;
    float gpa;
};

// Function taking a struct pointer ('->' accesses members through a pointer)
void updateGPA(struct Student *s, float newGPA) {
    s->gpa = newGPA; // Same as (*s).gpa = newGPA;
}


int main(void)
{
    // --- PART 1: Testing Recursion ---
    printf("1. Recursion:\n");
    printf("   Factorial of 5: %d\n\n", factorial(5)); // Outputs 120


    // --- PART 2: Testing Structs ---
    printf("2. Structs:\n");
    struct Student s1;
    strcpy(s1.name, "Miles Abdalla"); // Use '.' dot operator to access struct members
    s1.age = 23;
    s1.gpa = 3.75f;

    updateGPA(&s1, 3.90f); // Pass struct address to modify it
    printf("   Student: %s | Age: %d | GPA: %.2f\n\n", s1.name, s1.age, s1.gpa);


    // --- PART 3: File Handling (Writing & Reading a .txt file) ---
    printf("3. File Handling:\n");

    // A. Writing to a file ("w" creates the file or overwrites it if it exists)
    FILE *filePtr = fopen("notes.txt", "w");
    if (filePtr == NULL) {
        printf("   Error opening file for writing!\n");
        return 1;
    }
    fprintf(filePtr, "Student: %s\nGPA: %.2f\n", s1.name, s1.gpa);
    fclose(filePtr); // Always close files when finished!
    printf("   Data saved to notes.txt\n");

    // B. Reading from a file ("r" opens an existing file for reading)
    filePtr = fopen("notes.txt", "r");
    if (filePtr == NULL) {
        printf("   Error opening file for reading!\n");
        return 1;
    }
    char line[100];
    printf("   Reading notes.txt:\n");
    while (fgets(line, sizeof(line), filePtr) != NULL) {
        printf("      %s", line);
    }
    fclose(filePtr);

    return 0;
}
