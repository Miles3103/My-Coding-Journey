#include <stdio.h>
#include <string.h> // Required for String Functions (strlen, strcpy, strcat, strcmp)
#include <ctype.h>  // Required for Character Functions (toupper, tolower, isalpha, isdigit)

// ==========================================
// CUSTOM FUNCTIONS FOR SECTION 9
// ==========================================

// 1. Read-only string parameter: use 'const char str[]' so the function can't alter it
void printGreeting(const char name[]) {
    printf("   Hello, %s! (Length inside function: %zu)\n", name, strlen(name));
}

// 2. Modifying a string inside a function: changes affect the original array!
void shoutString(char str[]) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = toupper(str[i]);
    }
}

// 3. Function that analyzes a string and returns an integer result
int countSpaces(const char str[]) {
    int spaces = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == ' ') {
            spaces++;
        }
    }
    return spaces;
}


int main()
{
    // ==========================================
    // 1. STRINGS (Declaring, Accessing, Modifying)
    // ==========================================
    char greeting[] = "Hello";
    printf("1. String: %s\n", greeting);
    printf("   First char: %c\n", greeting[0]); // 'H'

    greeting[0] = 'J'; // Modify a single character
    printf("   Modified: %s\n\n", greeting);   // "Jello"


    // ==========================================
    // 2. THE NULL CHARACTER ('\0')
    // ==========================================
    // C strings end with '\0' so functions know where the text stops.
    // Manual character array equivalent to "Hi":
    char manualStr[] = {'H', 'i', '\0'};
    printf("2. Manual string: %s\n", manualStr);
    printf("   strlen (excludes '\\0'): %zu\n", strlen(manualStr)); // 2
    printf("   sizeof (includes '\\0'): %zu\n\n", sizeof(manualStr)); // 3


    // ==========================================
    // 3. STRINGS AND LOOPS
    // ==========================================
    char word[] = "Code";
    printf("3. Looping through \"%s\": ", word);
    // Loop until we hit the null character '\0'
    for (int i = 0; word[i] != '\0'; i++) {
        printf("%c-", word[i]); // Prints: C-o-d-e-
    }
    printf("\n\n");


    // ==========================================
    // 4. SPECIAL CHARACTERS (Escape Sequences)
    // ==========================================
    // Use backslash (\) to include quotes, backslashes, newlines, or tabs
    char quote[] = "4. She said, \"C is fun!\"\n\tFile path: C:\\Programs\\c_fun\n\n";
    printf("%s", quote);


    // ==========================================
    // 5. STRING FUNCTIONS (<string.h>)
    // ==========================================
    char s1[30] = "Hello";
    char s2[] = " World";
    char s3[30];

    strcat(s1, s2);               // Concatenate (append s2 onto s1) -> "Hello World"
    strcpy(s3, s1);               // Copy s1 into s3
    int cmp = strcmp(s1, s3);     // Compare: returns 0 if identical

    printf("5. String Functions:\n");
    printf("   Concatenated: %s (Length: %zu)\n", s1, strlen(s1));
    printf("   Copied: %s | Equal? %s\n\n", s3, (cmp == 0) ? "Yes" : "No");


    // ==========================================
    // 6. CHARACTER FUNCTIONS (<ctype.h>)
    // ==========================================
    char ch = 'a';
    printf("6. Character Functions on '%c':\n", ch);
    printf("   toupper: %c\n", toupper(ch));                 // 'A'
    printf("   tolower: %c\n", tolower('Z'));                // 'z'
    printf("   isalpha: %s\n", isalpha(ch) ? "Yes" : "No");  // Yes (is a letter)
    printf("   isdigit: %s\n\n", isdigit('5') ? "Yes" : "No"); // Yes (is a number)


    // ==========================================
    // 7. ARRAYS OF STRINGS (2D char array)
    // ==========================================
    // 3 strings, each with a maximum length of 9 chars + '\0' (10 total)
    char languages[3][10] = {"C", "C++", "Python"};
    int count = sizeof(languages) / sizeof(languages[0]);

    printf("7. Array of Strings:\n");
    for (int i = 0; i < count; i++) {
        printf("   [%d]: %s\n", i, languages[i]);
    }
    printf("\n");


    // ==========================================
    // 8. CODE CHALLENGE: Count Vowels & Convert to Uppercase
    // ==========================================
    char text[] = "Hello World 2026";
    int vowels = 0;

    for (int i = 0; text[i] != '\0'; i++) {
        char lower = tolower(text[i]);
        if (lower == 'a' || lower == 'e' || lower == 'i' || lower == 'o' || lower == 'u') {
            vowels++;
        }
        text[i] = toupper(text[i]); // Convert entire string to uppercase
    }

    printf("8. Code Challenge Result:\n");
    printf("   Uppercase: %s\n", text);
    printf("   Vowel count: %d\n\n", vowels);


    // ==========================================
    // 9. STRINGS AND CUSTOM FUNCTIONS
    // ==========================================
    char message[] = "c functions rock";
    printf("9. Strings and Functions:\n");

    printGreeting("Miles");                        // Pass a string literal
    shoutString(message);                          // Modifies 'message' in-place
    printf("   After shoutString(): %s\n", message);
    printf("   Spaces in message: %d\n", countSpaces(message));

    return 0;
}
