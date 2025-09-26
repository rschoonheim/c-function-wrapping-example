//
// Created by romano on 9/26/25.
//

#include "app_lib.h"

#include <stdio.h>
#include <stdlib.h>

int* allocate_numbers(int count) {
    // Validate input
    if (count <= 0) {
        return NULL;
    }

    // Allocate memory
    int* numbers = malloc(sizeof(int) * count);
    if (numbers == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for %d integers\n", count);
        return NULL;
    }

    return numbers;
}

void free_numbers(int* numbers) {
    // Safe to call with NULL pointer
    free(numbers);
}

int fill_numbers(int* numbers, int count, int base, int step) {
    // Validate input
    if (numbers == NULL || count <= 0) {
        return -1;
    }

    // Fill the array with sequential values
    for (int i = 0; i < count; i++) {
        numbers[i] = base + (i * step);
    }

    return 0;
}

int print_numbers(const int* numbers, int count) {
    // Validate input
    if (numbers == NULL || count <= 0) {
        return -1;
    }

    // Print each number with its index
    printf("Array contents (%d integers):\n", count);
    for (int i = 0; i < count; i++) {
        printf("  [%d]: %d\n", i, numbers[i]);
    }
    printf("\n");

    return 0;
}
