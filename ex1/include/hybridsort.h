#ifndef HYBRIDSORT_H
#define HYBRIDSORT_H

#include <stddef.h>

/**
 * @brief Sorts an array using the Hybrid Sort algorithm.
 *
 * The algorithm uses Quick Sort for large partitions and switches to
 * a simpler algorithm (e.g., Selection Sort) when the partition size
 * is less than or equal to k.
 *
 * @param base Pointer to the first element of the array to be sorted.
 * @param nitems Number of elements in the array.
 * @param size Size in bytes of each element.
 * @param k Threshold for switching to the base sorting algorithm.
 * @param compar Pointer to the comparison function.
 *               It must return an integer less than, equal to, or greater than zero
 *               if the first argument is considered to be respectively less than,
 *               equal to, or greater than the second.
 */
void hybridsort(void *base, size_t nitems, size_t size, size_t k,
                int (*compar)(const void *, const void *));

#endif // HYBRIDSORT_H
