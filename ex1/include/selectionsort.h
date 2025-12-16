#ifndef SELECTION_SORT_H
#define SELECTION_SORT_H

#include <stddef.h>

/**
 * @brief Sorts an array in place using the selection sort algorithm.
 *
 * The function scans the buffer pointed to by @p base, repeatedly selecting
 * the smallest element according to @p compar and moving it to the front.
 * The array is left untouched if @p base is NULL or if @p nitems is less than 2.
 *
 * @param base Pointer to the first element of the buffer to sort.
 * @param nitems Number of elements stored in the buffer.
 * @param size Size in bytes of each element in the buffer.
 * @param compar Comparison callback that returns a negative value if the first
 *               argument is smaller than the second, zero if they are equal,
 *               and a positive value otherwise.
 */
void selectionsort(void *base, size_t nitems, size_t size,
                   int (*compar)(const void *, const void *));



#endif
