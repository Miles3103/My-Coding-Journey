#include <stdio.h>
#include <unistd.h> // Required for the write() system call

int main(void)
{
    // 1. Standard formatted print
    printf("Hello, World!\n");
    
    // 2. Automatically adds a newline at the end
    puts("Welcome to C!");
    
    // 3. Low-level write to stdout (file descriptor 1) with byte count
    write(1, "Learning C is fun\n", 18);

    return 0;
}