#include <stdio.h>
#include <stdlib.h>
#include "app_lib.h"

int main(void) {
    int * numbers = allocate_numbers(10);

    // Initialize the array
    //
    for (int i = 0; i < 10; i++) {
        numbers[i] = i * 2;
    }

    // Print each number
    //
    printf("Numbers in memory:\n");
    for (int i = 0; i < 10; i++) {
        printf("%d: %d\n", i, numbers[i]);
    }

    free_numbers(numbers);

    return 0;
}
