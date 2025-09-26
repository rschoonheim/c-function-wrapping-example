#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../app/app_lib.h"

// Global variables for tracking allocations
static size_t total_allocations = 0;
static size_t total_allocated_bytes = 0;
static size_t allocation_count = 0;
static bool simulate_failure = false;

// External declaration for the real malloc function
extern void* __real_malloc(size_t size);

/**
 * @brief Wrapper for malloc that tracks allocations and can simulate failures
 *
 * @param size Size of memory to allocate
 * @return void* Pointer to allocated memory or NULL if allocation fails
 */
void* __wrap_malloc(size_t size) {
    // Track allocation attempt
    allocation_count++;

    printf("[WRAP] Malloc call #%zu - Requesting %zu bytes\n", allocation_count, size);

    // Simulate memory allocation failure if enabled
    if (simulate_failure) {
        printf("[WRAP] Simulating allocation failure\n");
        return NULL;
    }

    // Call the real malloc function
    void* ptr = __real_malloc(size);

    // Track successful allocations
    if (ptr != NULL) {
        total_allocations++;
        total_allocated_bytes += size;
        printf("[WRAP] Allocation successful at address %p\n", ptr);
    } else {
        printf("[WRAP] Allocation failed (real malloc returned NULL)\n");
    }

    return ptr;
}

/**
 * @brief Enables/disables simulated memory allocation failures
 */
void set_malloc_failure(bool should_fail) {
    simulate_failure = should_fail;
    printf("[TEST] %s malloc failure simulation\n",
           should_fail ? "Enabling" : "Disabling");
}

/**
 * @brief Prints memory allocation statistics
 */
void print_allocation_stats(void) {
    printf("\n=== Memory Allocation Statistics ===\n");
    printf("Total allocation attempts: %zu\n", allocation_count);
    printf("Successful allocations:    %zu\n", total_allocations);
    printf("Total bytes allocated:     %zu\n", total_allocated_bytes);
    printf("===================================\n\n");
}

/**
 * @brief Test normal memory allocation functionality
 */
void test_normal_allocation(void) {
    printf("\n[TEST] Testing normal memory allocation\n");
    printf("----------------------------------------\n");

    const int ARRAY_SIZE = 5;

    // Allocate memory for the array
    int* numbers = allocate_numbers(ARRAY_SIZE);
    if (numbers == NULL) {
        fprintf(stderr, "[TEST] Allocation failed unexpectedly\n");
        return;
    }

    // Initialize and display the array
    fill_numbers(numbers, ARRAY_SIZE, 10, 5);
    print_numbers(numbers, ARRAY_SIZE);

    // Clean up
    free_numbers(numbers);
    printf("[TEST] Memory freed successfully\n");
}

/**
 * @brief Test allocation failure handling
 */
void test_allocation_failure(void) {
    printf("\n[TEST] Testing allocation failure handling\n");
    printf("------------------------------------------\n");

    // Enable malloc failure simulation
    set_malloc_failure(true);

    // Try to allocate memory
    int* numbers = allocate_numbers(10);

    // Check if failure was handled correctly
    if (numbers == NULL) {
        printf("[TEST] Allocation failure was handled correctly\n");
    } else {
        printf("[TEST] ERROR: Allocation should have failed but didn't\n");
        free_numbers(numbers);
    }

    // Disable malloc failure simulation
    set_malloc_failure(false);
}

/**
 * @brief Main test program
 */
int main(void) {
    printf("=== Memory Wrapping Test Program ===\n\n");

    // Run tests
    test_normal_allocation();
    test_allocation_failure();

    // Print final allocation statistics
    print_allocation_stats();

    printf("Tests completed.\n");
    return EXIT_SUCCESS;
}