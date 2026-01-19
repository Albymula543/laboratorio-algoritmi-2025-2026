#include "bfs.h"
#include "graph.h"
#include "hash_table.h"
#include <stdlib.h>

// ============================================================================
// STRUTTURA DATI CODA (QUEUE) - IMPLEMENTAZIONE PRIVATA
// ============================================================================

/**
 * @brief Nodo della lista linkata che implementa la coda.
 * 
 * Ogni nodo contiene un puntatore al dato (void*) e un puntatore
 * al prossimo nodo nella sequenza.
 */
typedef struct QueueNode {
    void *data;              /**< Puntatore al dato memorizzato */
    struct QueueNode *next;  /**< Puntatore al prossimo nodo */
} node;

/**
 * @brief Struttura coda (Queue) implementata come lista linkata.
 * 
 * Mantiene puntatori alla testa (head) e alla coda (tail) per
 * garantire operazioni O(1) sia per enqueue che per dequeue.
 * 
 * Invarianti:
 * - Se size == 0, allora head == NULL e tail == NULL
 * - Se size == 1, allora head == tail
 * - Se size > 1, allora head != tail
 * - tail->next == NULL sempre (ultimo nodo)
 */
typedef struct Queue {
    node *head;  /**< Puntatore al primo elemento (front) */
    node *tail;  /**< Puntatore all'ultimo elemento (back) */
    int size;    /**< Numero di elementi nella coda */
} queue;

/**
 * @brief Crea una coda vuota.
 * 
 * Alloca e inizializza una nuova coda FIFO (First-In-First-Out).
 * 
 * @return Puntatore alla coda creata, NULL in caso di errore allocazione
 * 
 * @note Complessità: O(1)
 */
queue *queue_create() {
    queue *q = (queue *)malloc(sizeof(queue));
    if (!q)
        return NULL;
    
    q->head = NULL;
    q->tail = NULL;
    q->size = 0;
    
    return q;
}

/**
 * @brief Aggiunge un elemento in coda (enqueue).
 * 
 * Inserisce l'elemento alla fine della coda (tail).
 * Operazione FIFO: il primo elemento inserito sarà il primo ad uscire.
 * 
 * Invariante preservato:
 * - Dopo l'inserimento, tail punta al nuovo nodo
 * - Se era vuota, head == tail
 * 
 * @param q La coda
 * @param data Puntatore al dato da inserire
 * 
 * @note Complessità: O(1)
 * @note Se malloc fallisce, la coda rimane invariata
 */
void queue_push(queue *q, void *data) {
    if (!q)
        return;
    
    // Alloca nuovo nodo
    node *new_node = (node *)malloc(sizeof(node));
    if (!new_node)
        return;
    
    new_node->data = data;
    new_node->next = NULL;
    
    if (q->size == 0) {
        // Coda vuota: head e tail puntano al nuovo nodo
        q->head = new_node;
        q->tail = new_node;
    } else {
        // Coda non vuota: aggiungi in coda
        q->tail->next = new_node;
        q->tail = new_node;
    }
    
    q->size++;
}

/**
 * @brief Rimuove e restituisce l'elemento in testa (dequeue).
 * 
 * Estrae l'elemento in testa alla coda (head), implementando
 * la semantica FIFO.
 * 
 * Invariante preservato:
 * - Dopo la rimozione, head punta al secondo elemento
 * - Se diventa vuota, head == NULL e tail == NULL
 * 
 * @param q La coda
 * @return Puntatore al dato estratto, NULL se coda vuota
 * 
 * @note Complessità: O(1)
 * @note Il nodo viene deallocato, ma il dato rimane valido
 */
void *queue_pop(queue *q) {
    if (!q || q->size == 0)
        return NULL;
    
    // Salva riferimento al nodo da rimuovere
    node *temp = q->head;
    void *data = temp->data;
    
    // Aggiorna head al prossimo nodo
    q->head = q->head->next;
    
    // Se la coda diventa vuota, aggiorna anche tail
    if (q->head == NULL) {
        q->tail = NULL;
    }
    
    // Libera il nodo (ma non il dato!)
    free(temp);
    q->size--;
    
    return data;
}

/**
 * @brief Verifica se la coda è vuota.
 * 
 * @param q La coda
 * @return 1 se vuota o NULL, 0 altrimenti
 * 
 * @note Complessità: O(1)
 */
int queue_is_empty(queue *q) {
    return (q == NULL || q->size == 0);
}

/**
 * @brief Libera tutta la memoria allocata per la coda.
 * 
 * Dealloca tutti i nodi della lista e la struttura coda.
 * NON libera i dati puntati dai nodi (responsabilità del chiamante).
 * 
 * @param q La coda da distruggere
 * 
 * @note Complessità: O(n) dove n = numero elementi in coda
 * @note Dopo questa chiamata, q non è più valida
 */
void queue_free(queue *q) {
    if (!q)
        return;
    
    // Libera tutti i nodi
    node *temp = q->head;
    while (temp) {
        node *next = temp->next;
        free(temp);
        temp = next;
    }
    
    // Libera la struttura coda
    free(q);
}

// ============================================================================
// TODO: Implementazione breadth_first_visit() nel prossimo commit
// ============================================================================
