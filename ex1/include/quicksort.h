#ifndef QUICKSORT_H
#define QUICKSORT_H

#include <stddef.h>

/**
 * @brief Sorts a generic array using the Quicksort algorithm.
 * 
 * @param base    Pointer to the start of the array.
 * @param nitems  Number of elements in the array.
 * @param size    Size in bytes of each element.
 * @param compar  Comparison function (returns <0, 0, >0).
 */
void quicksort(void *base, size_t nitems, size_t size,
               int (*compar)(const void *, const void *));

#endif // QUICKSORT_H
