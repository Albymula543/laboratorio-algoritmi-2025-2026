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
// ALGORITMO BREADTH-FIRST SEARCH (BFS)
// ============================================================================

/**
 * @brief Esegue una visita in ampiezza (BFS) del grafo partendo da un nodo.
 * 
 * Implementazione dell'algoritmo BFS classico:
 * 1. Inizializza coda con nodo start
 * 2. Marca start come visitato
 * 3. Mentre coda non vuota:
 *    a. Estrai nodo corrente (dequeue)
 *    b. Processa nodo (aggiungi a risultato)
 *    c. Per ogni vicino non visitato:
 *       - Marca come visitato
 *       - Accoda (enqueue)
 * 
 * Esempio esecuzione:
 * 
 *   Grafo: A--B--C
 *          |
 *          D
 * 
 *   BFS da A:
 *   Step 1: queue=[A], visited={A}
 *   Step 2: process A, queue=[B,D], visited={A,B,D}
 *   Step 3: process B, queue=[D,C], visited={A,B,D,C}
 *   Step 4: process D, queue=[C], visited={A,B,D,C}
 *   Step 5: process C, queue=[], visited={A,B,D,C}
 *   Result: [A, B, D, C]
 * 
 * @param gr Il grafo da visitare
 * @param start Il nodo di partenza
 * @param compare Funzione per confrontare nodi
 * @param hash Funzione per calcolare hash dei nodi
 * @return Array NULL-terminated di puntatori ai nodi nell'ordine BFS,
 *         NULL in caso di errore o se start non è nel grafo
 */
void **breadth_first_visit(Graph gr, void *start,
                           int (*compare)(const void *, const void *),
                           unsigned long (*hash)(const void *)) {
    // ========================================================================
    // FASE 1: VALIDAZIONE INPUT
    // ========================================================================
    
    if (!gr || !start || !compare || !hash)
        return NULL;
    
    // Verifica che il nodo start esista nel grafo
    if (!graph_contains_node(gr, start))
        return NULL;
    
    // ========================================================================
    // FASE 2: ALLOCAZIONE STRUTTURE DATI
    // ========================================================================
    
    // Alloca array per risultato (max num_nodes + 1 per NULL terminatore)
    int max_nodes = graph_num_nodes(gr);
    void **order = (void **)malloc(sizeof(void *) * (max_nodes + 1));
    if (!order)
        return NULL;
    
    // Crea Hash Table per tracciare nodi visitati (O(1) lookup)
    HashTable *visited = hash_table_create(compare, hash);
    if (!visited) {
        free(order);
        return NULL;
    }
    
    // Crea coda FIFO per BFS
    queue *q = queue_create();
    if (!q) {
        hash_table_free(visited);
        free(order);
        return NULL;
    }
    
    // ========================================================================
    // FASE 3: INIZIALIZZAZIONE BFS
    // ========================================================================
    
    int idx = 0;  // Indice nell'array order
    
    // Marca nodo start come visitato
    hash_table_put(visited, start, start);
    
    // Accoda nodo start
    queue_push(q, start);
    
    // ========================================================================
    // FASE 4: LOOP PRINCIPALE BFS
    // ========================================================================
    
    while (!queue_is_empty(q)) {
        // Estrai prossimo nodo dalla coda (FIFO!)
        void *current = queue_pop(q);
        
        // Aggiungi nodo corrente all'ordine di visita
        order[idx++] = current;
        
        // Recupera tutti i vicini del nodo corrente
        void **neighbours = graph_get_neighbours(gr, current);
        int num_neigh = graph_num_neighbours(gr, current);
        
        if (neighbours) {
            // Itera tutti i vicini
            for (int i = 0; i < num_neigh; i++) {
                void *neighbor = neighbours[i];
                
                // Se il vicino non è stato ancora visitato
                if (!hash_table_contains_key(visited, neighbor)) {
                    // Marca come visitato (importante: PRIMA di accodare!)
                    hash_table_put(visited, neighbor, neighbor);
                    
                    // Accoda per visita futura
                    queue_push(q, neighbor);
                }
            }
            
            // Libera array neighbours (allocato da graph_get_neighbours)
            free(neighbours);
        }
    }
    
    // ========================================================================
    // FASE 5: FINALIZZAZIONE
    // ========================================================================
    
    // Termina array con NULL (convenzione NULL-terminated)
    order[idx] = NULL;
    
    // Cleanup strutture ausiliarie
    queue_free(q);
    hash_table_free(visited);
    
    // Restituisce l'ordine di visita
    return order;
}
