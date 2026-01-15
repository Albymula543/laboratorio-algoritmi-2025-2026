#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include <stddef.h>
#include "hash_table.h"

/**
 * @brief Opaque structure for the Priority Queue.
 * 
 * The Priority Queue is implemented as a ternary heap (3 children per node)
 * with a supporting HashMap for O(1) contains and remove operations.
 */
typedef struct PriorityQueue PriorityQueue;

/**
 * @brief Creates a new empty Priority Queue.
 * 
 * @param f1 Comparison function. Returns >0 if first element has higher priority.
 * @param f2 Hash function for elements (used for internal HashMap).
 * @return Pointer to the new Priority Queue, or NULL on error.
 */
PriorityQueue* priority_queue_create(int (*f1)(const void*, const void*),
                                     unsigned long (*f2)(const void*));

/**
 * @brief Inserts an element into the queue.
 * 
 * @param pq Pointer to the Priority Queue.
 * @param data Element to insert.
 * @return 1 on success, 0 on failure (e.g., element already present or NULL).
 */
int priority_queue_push(PriorityQueue* pq, void* data);

/**
 * @brief Checks if an element is present in the queue.
 * Must be O(1) using the internal HashMap.
 * 
 * @param pq Pointer to the Priority Queue.
 * @param data Element to search.
 * @return 1 if present, 0 otherwise.
 */
int priority_queue_contains(const PriorityQueue* pq, const void* data);

/**
 * @brief Returns the element with highest priority without removing it.
 * 
 * @param pq Pointer to the Priority Queue.
 * @return Pointer to the top element, or NULL if queue is empty.
 */
void* priority_queue_top(const PriorityQueue* pq);

/**
 * @brief Removes the element with highest priority from the queue.
 * 
 * @param pq Pointer to the Priority Queue.
 */
void priority_queue_pop(PriorityQueue* pq);

/**
 * @brief Removes a specific element from the queue.
 * Must be efficient (not linear).
 * 
 * @param pq Pointer to the Priority Queue.
 * @param data Element to remove.
 * @return 1 if removed successfully, 0 if element not found.
 */
int priority_queue_remove(PriorityQueue* pq, const void* data);

/**
 * @brief Returns the number of elements in the queue.
 * 
 * @param pq Pointer to the Priority Queue.
 * @return Number of elements.
 */
int priority_queue_size(const PriorityQueue* pq);

/**
 * @brief Frees all memory allocated by the Priority Queue.
 * Does not free the elements themselves (user's responsibility).
 * 
 * @param pq Pointer to the Priority Queue to free.
 */
void priority_queue_free(PriorityQueue* pq);

#endif // PRIORITY_QUEUE_H
