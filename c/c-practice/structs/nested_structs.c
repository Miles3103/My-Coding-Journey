#include <stdio.h>

struct Owner {
    char firstName[16];
    char lastName[16];
};

struct Car {
    char brand[30];
    int year;
    struct Owner owner;   // field name is "owner"
};

int main(void) {
    struct Owner owner1 = {"Milea", "Adam"};
    struct Car car1 = {"Toyota", 2010, owner1};   // this part was fine
    struct Owner owner2 = {"Abdalla", "Ali"};
    struct Car car2 = {"Toyota", 2016, owner2};

    printf("Car: %s (%d)\n", car1.brand, car1.year);
    printf("Owner: %s %s\n", car1.owner.firstName, car1.owner.lastName);
    printf("Car: %s (%d)\n", car2.brand, car2.year);
    printf("Owner: %s %s\n", car2.owner.firstName, car2.owner.lastName);

    return 0;
}