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
 * @brief Helper function to update element position in HashMap.
 * 
 * The HashMap stores element -> int* (pointer to index).
 * This function updates or creates the mapping.
 * 
 * @param map The HashMap.
 * @param key The element (void* pointer).
 * @param index The new position in the heap array.
 */
static void map_update_index(HashTable* map, void* key, int index) {
    // Cerca se l'elemento è già nella map
    int* idx_ptr = (int*)hash_table_get(map, key);
    
    if (idx_ptr) {
        // Elemento già presente, aggiorna solo il valore
        *idx_ptr = index;
    } else {
        // Elemento nuovo, alloca memoria per l'indice
        idx_ptr = (int*)malloc(sizeof(int));
        if (idx_ptr) {
            *idx_ptr = index;
            hash_table_put(map, key, idx_ptr);
        }
    }
}

/**
 * @brief Swaps two elements in the heap and updates their indices in the map.
 * 
 * This is a crucial operation that maintains consistency between
 * the heap array and the HashMap.
 * 
 * @param pq The Priority Queue.
 * @param index_a First index.
 * @param index_b Second index.
 */
static void pq_swap(PriorityQueue* pq, int index_a, int index_b) {
    // Scambio fisico nel vettore heap
    void* temp = pq->heap[index_a];
    pq->heap[index_a] = pq->heap[index_b];
    pq->heap[index_b] = temp;
    
    // Aggiorna le posizioni nella mappa
    // Elemento che era in A ora è in B
    map_update_index(pq->map, pq->heap[index_a], index_a);
    // Elemento che era in B ora è in A
    map_update_index(pq->map, pq->heap[index_b], index_b);
}

/**
 * @brief Restores heap property by moving element up (bubble-up).
 * 
 * Used after inserting a new element at the end of the heap.
 * Time complexity: O(log_3 n)
 * 
 * @param pq The Priority Queue.
 * @param index Starting position of the element to bubble up.
 */
static void bubble_up(PriorityQueue* pq, int index) {
    // Continua finché non raggiungi la radice
    while (index > 0) {
        // Calcola l'indice del padre in un heap ternario
        int parent = (index - 1) / 3;
        
        // Confronta priorità: se figlio > padre, viola proprietà heap
        if (pq->compare(pq->heap[index], pq->heap[parent]) > 0) {
            // Scambia figlio con padre
            pq_swap(pq, index, parent);
            // Continua dal padre
            index = parent;
        } else {
            // Proprietà heap rispettata, esci
            break;
        }
    }
}

/**
 * @brief Restores heap property by moving element down (bubble-down).
 * 
 * Used after replacing root with last element during pop.
 * At each step, finds the child with maximum priority among 3 children
 * and swaps if necessary.
 * 
 * Time complexity: O(log_3 n)
 * 
 * @param pq The Priority Queue.
 * @param index Starting position of the element to bubble down.
 */
static void bubble_down(PriorityQueue* pq, int index) {
    int size = (int)pq->size;
    
    // Continua finché ci sono potenziali figli
    while (1) {
        // Calcola indici dei 3 figli in un heap ternario
        int child1 = 3 * index + 1;
        int child2 = 3 * index + 2;
        int child3 = 3 * index + 3;
        
        // Trova il figlio con priorità massima
        int largest = index;  // Inizialmente assume che il padre sia il massimo
        
        // Controlla figlio 1
        if (child1 < size && pq->compare(pq->heap[child1], pq->heap[largest]) > 0) {
            largest = child1;
        }
        
        // Controlla figlio 2
        if (child2 < size && pq->compare(pq->heap[child2], pq->heap[largest]) > 0) {
            largest = child2;
        }
        
        // Controlla figlio 3
        if (child3 < size && pq->compare(pq->heap[child3], pq->heap[largest]) > 0) {
            largest = child3;
        }
        
        // Se il padre non è il massimo, scambia con il figlio maggiore
        if (largest != index) {
            pq_swap(pq, index, largest);
            // Continua bubble-down dalla posizione del figlio
            index = largest;
        } else {
            // Proprietà heap rispettata, esci
            break;
        }
    }
}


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
 * @brief Inserts an element into the priority queue.
 * 
 * Time complexity: O(log_3 n) amortized
 * - O(1) if no resize needed and element stays at bottom
 * - O(log_3 n) for bubble-up in worst case
 * - O(n) if resize needed (amortized to O(1))
 * 
 * The function:
 * 1. Checks if element already exists (no duplicates allowed)
 * 2. Resizes heap array if necessary (doubles capacity)
 * 3. Inserts element at end of heap
 * 4. Updates HashMap with element position
 * 5. Restores heap property via bubble-up
 * 
 * @param pq Pointer to the Priority Queue.
 * @param data Element to insert (void* pointer).
 * @return 1 on success, 0 on failure:
 *         - pq is NULL
 *         - data is NULL
 *         - element already exists
 *         - memory allocation fails
 */
int priority_queue_push(PriorityQueue* pq, void* data) {
    // Validazione parametri
    if (!pq || !data) {
        return 0;
    }
    
    // Controlla se l'elemento è già presente (no duplicati)
    if (hash_table_contains_key(pq->map, data)) {
        // L'elemento esiste già, push fallisce
        return 0;
    }
    
    // Controlla se serve ridimensionare l'array
    if (pq->size == pq->capacity) {
        // Raddoppia la capacità
        size_t new_capacity = pq->capacity * 2;
        void** new_heap = (void**)realloc(pq->heap, new_capacity * sizeof(void*));
        
        if (!new_heap) {
            // Realloc fallita, mantieni heap originale
            fprintf(stderr, "Error: Failed to resize heap array\n");
            return 0;
        }
        
        // Aggiorna puntatori
        pq->heap = new_heap;
        pq->capacity = new_capacity;
    }
    
    // Inserisci elemento alla fine dell'heap
    int index = (int)pq->size;
    pq->heap[index] = data;
    
    // Aggiorna HashMap: elemento -> indice
    map_update_index(pq->map, data, index);
    
    // Incrementa size
    pq->size++;
    
    // Ripristina proprietà heap tramite bubble-up
    bubble_up(pq, index);
    
    return 1;
}

/**
 * @brief Returns the element with highest priority without removing it.
 * 
 * Time complexity: O(1)
 * 
 * In a max-heap, the root (index 0) always contains the element
 * with the highest priority.
 * 
 * @param pq Pointer to the Priority Queue.
 * @return Pointer to the top element, or NULL if:
 *         - pq is NULL
 *         - queue is empty
 */
void* priority_queue_top(const PriorityQueue* pq) {
    // Validazione
    if (!pq || pq->size == 0) {
        return NULL;
    }
    
    // La radice è sempre in posizione 0
    return pq->heap[0];
}

/**
 * @brief Removes the element with highest priority from the queue.
 * 
 * Time complexity: O(log_3 n)
 * 
 * Algorithm:
 * 1. Save the root element
 * 2. Remove root's index from HashMap and free the int*
 * 3. Replace root with last element in heap
 * 4. Update HashMap for the moved element
 * 5. Decrease size
 * 6. Restore heap property via bubble-down
 * 
 * @param pq Pointer to the Priority Queue.
 */
void priority_queue_pop(PriorityQueue* pq) {
    // Validazione
    if (!pq || pq->size == 0) {
        return;  // Coda vuota, non fare nulla
    }
    
    // Salva riferimento alla radice
    void* root = pq->heap[0];
    
    // Recupera e libera l'int* associato alla radice nella map
    int* root_idx = (int*)hash_table_get(pq->map, root);
    if (root_idx) {
        free(root_idx);  // Libera memoria allocata per l'indice
    }
    
    // Rimuovi la radice dalla HashMap
    hash_table_remove(pq->map, root);
    
    // Caso speciale: se c'è più di un elemento
    if (pq->size > 1) {
        // Prendi l'ultimo elemento
        void* last = pq->heap[pq->size - 1];
        
        // Metti l'ultimo elemento in posizione 0 (radice)
        pq->heap[0] = last;
        
        // Aggiorna la posizione dell'ultimo elemento nella map
        map_update_index(pq->map, last, 0);
        
        // Riduci size
        pq->size--;
        
        // Ripristina proprietà heap tramite bubble-down
        bubble_down(pq, 0);
    } else {
        // Caso size == 1: semplicemente riduci size
        pq->size--;
    }
}

/**
 * @brief Checks if an element is present in the queue.
 * 
 * Time complexity: O(1) average case, O(n) worst case
 * 
 * This operation is efficient thanks to the HashMap auxiliary structure.
 * Without the HashMap, we would need O(n) linear search through the heap.
 * 
 * The HashMap maintains a mapping: element -> position in heap
 * If the element has an entry in the map, it's in the queue.
 * 
 * @param pq Pointer to the Priority Queue.
 * @param data Element to search for.
 * @return 1 if element is present in the queue, 0 otherwise.
 *         Returns 0 if pq or data is NULL.
 */
int priority_queue_contains(const PriorityQueue* pq, const void* data) {
    // Validazione parametri
    if (!pq || !data) {
        return 0;
    }
    
    // Delega alla HashMap per la ricerca O(1)
    return hash_table_contains_key(pq->map, data);
}

/**
 * @brief Removes a specific element from the queue.
 * 
 * Time complexity: O(log_3 n)
 * - O(1) to find element using HashMap
 * - O(log_3 n) to restore heap property
 * 
 * Algorithm:
 * 1. Find element position using HashMap (O(1))
 * 2. If not found, return 0
 * 3. If element is last, just decrease size
 * 4. Otherwise:
 *    a. Replace element with last element in heap
 *    b. Update HashMap for moved element
 *    c. Decide rebalancing direction:
 *       - If moved element > parent → bubble-up
 *       - Otherwise → bubble-down
 * 
 * The rebalancing direction depends on the priority of the moved element:
 * - If it's larger than its parent, it violates heap property upward
 * - If it's smaller, it might violate heap property downward
 * 
 * @param pq Pointer to the Priority Queue.
 * @param data Element to remove.
 * @return 1 if element was removed successfully, 0 if:
 *         - pq is NULL
 *         - data is NULL
 *         - element not found in queue
 */
int priority_queue_remove(PriorityQueue* pq, const void* data) {
    // Validazione parametri
    if (!pq || !data) {
        return 0;
    }
    
    // Step 1: Trova l'elemento nella HashMap (O(1))
    int* idx_ptr = (int*)hash_table_get(pq->map, data);
    if (!idx_ptr) {
        // Elemento non presente nella coda
        return 0;
    }
    
    // Salva l'indice e libera la memoria dell'int*
    int index = *idx_ptr;
    free(idx_ptr);
    
    // Step 2: Rimuovi l'elemento dalla HashMap
    hash_table_remove(pq->map, data);
    
    // Step 3: Caso speciale - elemento è l'ultimo
    if (index == (int)pq->size - 1) {
        // Semplicemente riduci size, già rimosso dalla map
        pq->size--;
        return 1;
    }
    
    // Step 4: Sostituisci elemento con l'ultimo
    void* last = pq->heap[pq->size - 1];
    pq->heap[index] = last;
    
    // Aggiorna posizione dell'ultimo elemento nella map
    map_update_index(pq->map, last, index);
    
    // Riduci size
    pq->size--;
    
    // Step 5: Ripristina proprietà heap
    // Decidi se serve bubble-up o bubble-down
    
    if (index > 0) {
        // Calcola parent
        int parent = (index - 1) / 3;
        
        // Se l'elemento spostato ha priorità > parent, viola heap verso l'alto
        if (pq->compare(pq->heap[index], pq->heap[parent]) > 0) {
            // Serve bubble-up
            bubble_up(pq, index);
        } else {
            // Altrimenti serve bubble-down
            // (include caso: element <= parent)
            bubble_down(pq, index);
        }
    } else {
        // index == 0 (era la radice, ora c'è un nuovo elemento)
        // Serve solo bubble-down
        bubble_down(pq, index);
    }
    
    return 1;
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
