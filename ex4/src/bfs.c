#include "bfs.h"
#include "graph.h"
#include <stdlib.h>
#include <string.h>

/**
 * @brief Struttura per rappresentare una coda semplice per la BFS.
 */
typedef struct queue_node {
    void *data;
    struct queue_node *next;
} QueueNode;

typedef struct queue {
    QueueNode *front;
    QueueNode *rear;
    int size;
} Queue;

/**
 * @brief Crea una nuova coda vuota.
 * @return Puntatore alla coda creata.
 */
static Queue *queue_create(void) {
    Queue *q = (Queue *)malloc(sizeof(Queue));
    if (!q) return NULL;
    q->front = NULL;
    q->rear = NULL;
    q->size = 0;
    return q;
}

/**
 * @brief Aggiunge un elemento in coda.
 * @param q Puntatore alla coda.
 * @param data Elemento da aggiungere.
 */
static void queue_enqueue(Queue *q, void *data) {
    QueueNode *node = (QueueNode *)malloc(sizeof(QueueNode));
    if (!node) return;
    
    node->data = data;
    node->next = NULL;
    
    if (q->rear == NULL) {
        q->front = q->rear = node;
    } else {
        q->rear->next = node;
        q->rear = node;
    }
    q->size++;
}

/**
 * @brief Rimuove e restituisce l'elemento in testa alla coda.
 * @param q Puntatore alla coda.
 * @return Elemento rimosso, o NULL se la coda è vuota.
 */
static void *queue_dequeue(Queue *q) {
    if (q->front == NULL) return NULL;
    
    QueueNode *temp = q->front;
    void *data = temp->data;
    
    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    
    free(temp);
    q->size--;
    return data;
}

/**
 * @brief Verifica se la coda è vuota.
 * @param q Puntatore alla coda.
 * @return 1 se vuota, 0 altrimenti.
 */
static int queue_is_empty(Queue *q) {
    return q->front == NULL;
}

/**
 * @brief Libera la memoria della coda.
 * @param q Puntatore alla coda.
 */
static void queue_free(Queue *q) {
    while (!queue_is_empty(q)) {
        queue_dequeue(q);
    }
    free(q);
}

/**
 * @brief Esegue una visita in ampiezza (BFS) del grafo.
 * @param gr Puntatore al grafo.
 * @param start Nodo di partenza.
 * @param compare Funzione di confronto per i nodi.
 * @param hash Funzione hash per i nodi.
 * @return Array di nodi visitati nell'ordine di visita, NULL se start non esiste.
 */
void **breadth_first_visit(Graph *gr, void *start, 
                          int (*compare)(const void*, const void*), 
                          unsigned long (*hash)(const void*)) {
    if (!gr || !start || !compare || !hash) return NULL;
    
    /* Verifica che il nodo di partenza esista */
    if (!graph_contains_node(gr, start)) return NULL;
    
    /* Crea la hash table per tenere traccia dei nodi visitati */
    HashTable *visited = hashtable_create(compare, hash);
    if (!visited) return NULL;
    
    /* Crea la coda per la BFS */
    Queue *queue = queue_create();
    if (!queue) {
        hashtable_free(visited);
        return NULL;
    }
    
    /* Alloca l'array per l'ordine di visita */
    int num_nodes = graph_num_nodes(gr);
    void **visit_order = (void **)malloc(num_nodes * sizeof(void *));
    if (!visit_order) {
        queue_free(queue);
        hashtable_free(visited);
        return NULL;
    }
    
    int visit_count = 0;
    
    /* Inizia la BFS dal nodo start */
    queue_enqueue(queue, start);
    hashtable_put(visited, start, (void *)1); /* Marca come visitato */
    
    while (!queue_is_empty(queue)) {
        void *current = queue_dequeue(queue);
        
        /* Aggiungi il nodo corrente all'ordine di visita */
        visit_order[visit_count++] = current;
        
        /* Ottieni i vicini del nodo corrente */
        void **neighbors = graph_get_neighbours(gr, current);
        int num_neighbors = graph_num_neighbours(gr, current);
        
        /* Visita tutti i vicini non ancora visitati */
        for (int i = 0; i < num_neighbors; i++) {
            if (!hashtable_contains_key(visited, neighbors[i])) {
                queue_enqueue(queue, neighbors[i]);
                hashtable_put(visited, neighbors[i], (void *)1);
            }
        }
        
        free(neighbors);
    }
    
    /* Libera le strutture ausiliarie */
    queue_free(queue);
    hashtable_free(visited);
    
    /* Se non tutti i nodi sono stati visitati, ridimensiona l'array */
    if (visit_count < num_nodes) {
        void **temp = (void **)realloc(visit_order, visit_count * sizeof(void *));
        if (temp) visit_order = temp;
    }
    
    /* Termina l'array con NULL per indicare la fine */
    visit_order = (void **)realloc(visit_order, (visit_count + 1) * sizeof(void *));
    visit_order[visit_count] = NULL;
    
    return visit_order;
}
