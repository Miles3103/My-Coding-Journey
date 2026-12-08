#include <stdio.h>
#include <string.h> // For strcspn() to remove trailing newline from fgets

int main()
{
    // 1. Reading numbers (int, float, double)
    // CRITICAL: Always put '&' before number/char variables in scanf!
    int age;
    float height;

    printf("Enter your age: ");
    scanf("%d", &age);

    printf("Enter your height (e.g., 1.75): ");
    scanf("%f", &height);


    // 2. Reading a single word (stops at first space)
    // Note: Do NOT put '&' before a char array (string) name
    char firstName[30];
    printf("Enter your first name (one word): ");
    scanf("%29s", firstName); // %29s prevents buffer overflow on a 30-char array


    // 3. Reading a full sentence/line WITH spaces using fgets()
    // IMPORTANT: Clear the leftover '\n' (Enter key) left in the input buffer by scanf!
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    char fullName[50];
    printf("Enter your full name (with spaces): ");
    fgets(fullName, sizeof(fullName), stdin);

    // Optional: fgets() keeps the '\n' when you press Enter; this line cleanly removes it
    fullName[strcspn(fullName, "\n")] = '\0';


    // Print everything back
    printf("\n--- Summary ---\n");
    printf("First Name: %s\n", firstName);
    printf("Full Name:  %s\n", fullName);
    printf("Age:        %d\n", age);
    printf("Height:     %.2f m\n", height);

    return 0;
}
