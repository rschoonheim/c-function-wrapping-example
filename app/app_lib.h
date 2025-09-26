#ifndef WRAPPING_MALLOC_APP_LIB_H
#define WRAPPING_MALLOC_APP_LIB_H

/**
 * @brief Allocates an array of integers
 *
 * @param count Number of integers to allocate
 * @return int* Pointer to the allocated array, or NULL if allocation fails
 */
int* allocate_numbers(int count);

/**
 * @brief Safely frees an array of integers
 *
 * @param numbers Pointer to the array to free, can be NULL
 */
void free_numbers(int* numbers);

/**
 * @brief Fills an array with sequential values starting from a base
 *
 * @param numbers Pointer to the array to fill
 * @param count Number of elements in the array
 * @param base Starting value for the sequence
 * @param step Increment between values
 * @return int 0 on success, -1 if numbers is NULL
 */
int fill_numbers(int* numbers, int count, int base, int step);

/**
 * @brief Prints the contents of an integer array
 *
 * @param numbers Pointer to the array to print
 * @param count Number of elements in the array
 * @return int 0 on success, -1 if numbers is NULL
 */
int print_numbers(const int* numbers, int count);

#endif //WRAPPING_MALLOC_APP_LIB_H