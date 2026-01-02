#include "../include/quicksort.h"
#include "../include/utils.h"

static void quicksort_recursive(void *base, size_t low, size_t high, size_t size, int (*compar)(const void *, const void *)) {
    if (low >= high) return;
    
    size_t pivotIndex = partition(base, low, high, size, compar);
    
    size_t left_bound = pivotIndex;
    while (left_bound > low && compar((char*)base + (left_bound - 1) * size, (char*)base + pivotIndex * size) == 0) {
        left_bound--;
    }
    
    size_t right_bound = pivotIndex;
    while (right_bound < high && compar((char*)base + (right_bound + 1) * size, (char*)base + pivotIndex * size) == 0) {
        right_bound++;
    }
    
    if (left_bound > low) {
        quicksort_recursive(base, low, left_bound - 1, size, compar);
    }
    
    if (high > right_bound) {
        quicksort_recursive(base, right_bound + 1, high, size, compar);
    }
}

void quicksort(void *base, size_t nitems, size_t size, int (*compar)(const void *, const void *)) {
    if (nitems <= 1 || !base) return;
    quicksort_recursive(base, 0, nitems - 1, size, compar);
}
