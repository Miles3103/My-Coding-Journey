#include <stdio.h>

int main() {
    int day = 4;

    switch (day) {
        case 1:
            printf("Monday\n");
            break;
        case 2:
            printf("Tuesday\n");
            break;
        case 3:
            printf("Wednesday\n");
            break;
        case 4:
            printf("Thursday\n"); // Matches day == 4, prints "Thursday"
            break;                // Exits the switch block immediately
        case 5:
            printf("Friday\n");
            break;
        case 6:
        case 7:
            // Multiple cases can share the same block (Fall-through)
            printf("Weekend!\n");
            break;
        default:
            // Runs if none of the cases above match
            printf("Invalid day number\n");
    }

    return 0;
}
