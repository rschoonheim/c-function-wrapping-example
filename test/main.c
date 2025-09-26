#include <stdio.h>
#include "../app//app_lib.h"

extern void* __real_malloc(size_t size);

void * __wrap_malloc(size_t size) {
    printf("Wrapped malloc called with size: %zu\n", size);
    return __real_malloc(size);
}



int main(void) {

    printf("Program Test\n");
    printf("-----------------\n");

    int * numbers = allocate_numbers(10);
    if (numbers == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    // Print pointer of the allocated memory
    //
    printf("Allocated memory address: %p\n", (void*)numbers);




    return 0;
}