#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>


/**
 * @brief Swaps two generic elements.
 * 
 * @param a Pointer to the first element.
 * @param b Pointer to the second element.
 * @param size Size in bytes of each element.
 */
void swap(void* a, void* b, size_t size);


/**
 * @brief Selects a pivot using the median-of-three strategy and places it at the beginning of the subarray.
 * 
 * This function considers the first, middle, and last elements of the subarray,
 * sorts them, and then swaps the median with the first element (`low`).
 * This helps in choosing a better pivot and avoiding worst-case scenarios for Quicksort.
 * 
 * @param base Pointer to the start of the array.
 * @param low The starting index of the subarray.
 * @param high The ending index of the subarray.
 * @param size The size in bytes of each element in the array.
 * @param compar The function used to compare two elements.
 */
void median_of_three(void *base, size_t low, size_t high, size_t size,
                            int (*compar)(const void *, const void *));

/**
 * @brief Partitions the subarray using the Lomuto partition scheme.
 * 
 * It takes the first element as the pivot (after `median_of_three` has been called),
 * and rearranges the array so that all elements smaller than or equal to the pivot
 * are on its left, and all elements greater than the pivot are on its right.
 * 
 * @param base Pointer to the start of the array.
 * @param low The starting index of the subarray.
 * @param high The ending index of the subarray.
 * @param size The size in bytes of each element in the array.
 * @param compar The function used to compare two elements.
 * @return The final index of the pivot element.
 */
size_t partition(void *base, size_t low, size_t high, size_t size,
                        int (*compar)(const void *, const void *));

#endif // UTILS_H
