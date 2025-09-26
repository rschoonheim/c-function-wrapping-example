#include <stdio.h>
#include <stdlib.h>
#include "app_lib.h"

/**
 * @brief Main application entry point
 *
 * Demonstrates array allocation, manipulation and proper cleanup
 * using the app_lib functions.
 */
int main(void) {
    const int ARRAY_SIZE = 10;

    printf("Memory Allocation Demo\n");
    printf("=====================\n\n");

    // Allocate memory for the array
    int* numbers = allocate_numbers(ARRAY_SIZE);
    if (numbers == NULL) {
        fprintf(stderr, "Failed to allocate memory. Exiting.\n");
        return EXIT_FAILURE;
    }

    // Initialize the array with even numbers (starting at 0, step 2)
    if (fill_numbers(numbers, ARRAY_SIZE, 0, 2) != 0) {
        fprintf(stderr, "Failed to initialize array. Exiting.\n");
        free_numbers(numbers);
        return EXIT_FAILURE;
    }

    // Display the array contents
    printf("Even numbers:\n");
    print_numbers(numbers, ARRAY_SIZE);

    // Modify some values for demonstration
    printf("Modifying array values...\n");
    for (int i = 0; i < ARRAY_SIZE; i += 3) {
        numbers[i] *= 10;
    }

    // Display the modified array
    printf("After modification:\n");
    print_numbers(numbers, ARRAY_SIZE);

    // Clean up resources
    printf("Freeing allocated memory...\n");
    free_numbers(numbers);

    printf("Program completed successfully.\n");
    return EXIT_SUCCESS;
}
