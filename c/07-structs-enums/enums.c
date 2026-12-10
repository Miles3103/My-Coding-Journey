#include <stdio.h>

// 1. Basic enum (values automatically start at 0)
enum OrderStatus {
    PENDING,    // 0
    PROCESSING, // 1
    SHIPPED,    // 2
    DELIVERED   // 3
};

// 2. Enum with custom integer values (using typedef for convenience)
typedef enum {
    HTTP_OK = 200,
    HTTP_BAD_REQUEST = 400,
    HTTP_UNAUTHORIZED, // Automatically increments to 401
    HTTP_NOT_FOUND = 404
} HttpStatus;

// Function taking an enum as a parameter
void printOrderStatus(enum OrderStatus status) {
    printf("Status code: %d -> ", status);
    
    // Enums work cleanly with switch statements
    switch (status) {
        case PENDING:
            printf("Order received, awaiting processing.\n");
            break;
        case PROCESSING:
            printf("Order is currently being packed.\n");
            break;
        case SHIPPED:
            printf("Order is on the way!\n");
            break;
        case DELIVERED:
            printf("Order has been delivered.\n");
            break;
        default:
            printf("Unknown status.\n");
    }
}

int main() {
    // 3. Declare and initialize an enum variable
    enum OrderStatus myOrder = PENDING;
    printOrderStatus(myOrder);

    // 4. Update the enum value
    myOrder = SHIPPED;
    printOrderStatus(myOrder);

    // 5. Using the typedef enum with custom values
    HttpStatus response = HTTP_NOT_FOUND;
    printf("\nServer returned HTTP code: %d\n", response);

    return 0;
}