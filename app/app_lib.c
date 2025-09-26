//
// Created by romano on 9/26/25.
//

#include "app_lib.h"

#include <stdlib.h>

int * allocate_numbers(int count) {
    int * numbers = malloc(sizeof(int) * count);
    if (numbers == NULL) {
        return NULL;
    }
    return numbers;
}

void free_numbers(int * numbers) {
    free(numbers);
}
