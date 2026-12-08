#include <stdio.h>

// ==========================================
// 1. GLOBAL SCOPE
// ==========================================
// Declared outside all functions -> accessible ANYWHERE in this file
int globalVar = 100;

void showScope(void)
{
    // Can read and modify globalVar
    printf("Inside showScope() -> globalVar: %d\n", globalVar);
    globalVar = 200;

    // ❌ Cannot access 'localVar' here because it belongs only to main()!
    // printf("%d", localVar); // Compiler error: 'localVar' undeclared
}

int main(void)
{
    // ==========================================
    // 2. LOCAL SCOPE
    // ==========================================
    // Declared inside main() -> exists ONLY inside main()'s { }
    int localVar = 50;

    printf("Inside main() -> localVar:  %d\n", localVar);
    printf("Inside main() -> globalVar: %d\n\n", globalVar);

    showScope(); // Changes globalVar to 200
    printf("Back in main() -> globalVar is now: %d\n\n", globalVar);


    // ==========================================
    // 3. BLOCK SCOPE (if, for, while)
    // ==========================================
    if (localVar > 10) {
        int blockVar = 999; // Exists ONLY inside this 'if' block
        printf("Inside if-block -> blockVar: %d\n", blockVar);
    }
    // ❌ printf("%d", blockVar); // Error! blockVar is destroyed at the closing '}'


    // ==========================================
    // 4. VARIABLE SHADOWING (Same Name)
    // ==========================================
    // A local variable with the same name hides the global one inside this function
    int globalVar = 10; // Local copy shadows the global 'globalVar' (200)
    printf("Shadowed local globalVar: %d\n", globalVar); // Prints 10

    return 0;
}
