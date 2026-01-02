#include "../include/hybridsort.h"
#include "../include/selectionsort.h"
#include "../include/quicksort.h"
#include "../include/utils.h"

static void hybridsort_recursive(void *base, size_t low, size_t high, size_t size, size_t k, int (*compar)(const void *, const void *)) {
    if (low >= high) return;
    
    if ((high - low + 1) < k) {
        selectionsort((char*)base + low * size, high - low + 1, size, compar);
        return;
    }
    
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
        hybridsort_recursive(base, low, left_bound - 1, size, k, compar);
    }
    
    if (high > right_bound) {
        hybridsort_recursive(base, right_bound + 1, high, size, k, compar);
    }
}

void hybridsort(void *base, size_t nitems, size_t size, size_t k, int (*compar)(const void *, const void *)) {
    if (!base || nitems <= 1) return;
    
    if (k == 0) {
        quicksort(base, nitems, size, compar);
        return;
    }
    
    if (k > nitems) {
        selectionsort(base, nitems, size, compar);
        return;
    }
    
    hybridsort_recursive(base, 0, nitems - 1, size, k, compar);
}
