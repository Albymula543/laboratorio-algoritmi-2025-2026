/**
 * @file priority_queue.c
 * @brief Implementation of Priority Queue using ternary heap.
 * 
 * A ternary heap has 3 children per node instead of 2.
 * Formulas: parent = (i-1)/3, children = 3i+1, 3i+2, 3i+3
 * 
 * A HashMap is used as auxiliary structure to achieve:
 * - O(1) contains operation
 * - O(log_3 n) remove operation (instead of O(n))
 */

#include "../include/priority_queue.h"
#include "../include/hash_table.h"
#include <stdlib.h>
#include <stdio.h>

/**
 * @brief Internal structure of the Priority Queue.
 * 
 * Fields:
 * - heap: dynamic array storing pointers to elements
 * - size: current number of elements
 * - capacity: allocated size of heap array
 * - map: HashMap mapping element -> index (for O(1) lookup)
 * - compare: comparison function (returns >0 if first has higher priority)
 */
struct PriorityQueue {
    void** heap;                                    // Array di puntatori agli elementi
    size_t size;                                    // Numero corrente di elementi
    size_t capacity;                                // Capacità allocata dell'array
    HashTable* map;                                 // Mappa elemento -> posizione nell'heap
    int (*compare)(const void*, const void*);       // Funzione di confronto priorità
};

/**
 * @brief Creates a new empty Priority Queue.
 * 
 * Complexity: O(1)
 * 
 * @param f1 Comparison function. Must return:
 *           - positive value if first argument has HIGHER priority
 *           - negative value if second argument has HIGHER priority
 *           - zero if equal priority
 * @param f2 Hash function for elements (used by internal HashMap).
 * @return Pointer to new PriorityQueue, or NULL if:
 *         - f1 or f2 are NULL
 *         - memory allocation fails
 */
PriorityQueue* priority_queue_create(int (*f1)(const void*, const void*),
                                     unsigned long (*f2)(const void*)) {
    // Validazione parametri
    if (!f1 || !f2) {
        fprintf(stderr, "Error: NULL function pointers passed to priority_queue_create\n");
        return NULL;
    }
    
    // Alloca la struttura principale
    PriorityQueue* pq = (PriorityQueue*)malloc(sizeof(PriorityQueue));
    if (!pq) {
        fprintf(stderr, "Error: Failed to allocate PriorityQueue structure\n");
        return NULL;
    }
    
    // Inizializza con capacità iniziale di 10 elementi
    pq->capacity = 10;
    pq->heap = (void**)malloc(pq->capacity * sizeof(void*));
    if (!pq->heap) {
        fprintf(stderr, "Error: Failed to allocate heap array\n");
        free(pq);
        return NULL;
    }
    
    // Inizializza size a 0 (coda vuota)
    pq->size = 0;
    
    // Salva la funzione di confronto
    pq->compare = f1;
    
    // Crea la HashMap di supporto per operazioni O(1)
    pq->map = hash_table_create(f1, f2);
    if (!pq->map) {
        fprintf(stderr, "Error: Failed to create HashMap\n");
        free(pq->heap);
        free(pq);
        return NULL;
    }
    
    return pq;
}

/**
 * @brief Frees all memory allocated by the Priority Queue.
 * 
 * Complexity: O(n) where n is the number of elements
 * 
 * This function:
 * 1. Frees all int* stored in the HashMap (n allocations)
 * 2. Frees the HashMap itself
 * 3. Frees the heap array
 * 4. Frees the PriorityQueue structure
 * 
 * NOTE: Does NOT free the elements themselves (void* pointers).
 *       The caller is responsible for managing element memory.
 * 
 * @param pq Pointer to the Priority Queue to free.
 */
void priority_queue_free(PriorityQueue* pq) {
    if (!pq) return;
    
    // Libera tutti gli int* allocati nella map (uno per ogni elemento)
    // Questi sono stati allocati in priority_queue_push
    for (size_t i = 0; i < pq->size; i++) {
        int* idx = (int*)hash_table_get(pq->map, pq->heap[i]);
        if (idx) {
            free(idx);  // Libera l'int* che punta all'indice
        }
    }
    
    // Libera la HashMap (gestisce la sua memoria interna)
    hash_table_free(pq->map);
    
    // Libera l'array heap
    free(pq->heap);
    
    // Libera la struttura principale
    free(pq);
}

/**
 * @brief Returns the number of elements in the queue.
 * 
 * Complexity: O(1)
 * 
 * @param pq Pointer to the Priority Queue.
 * @return Number of elements, or 0 if pq is NULL.
 */
int priority_queue_size(const PriorityQueue* pq) {
    if (!pq) return 0;
    return (int)pq->size;
}
