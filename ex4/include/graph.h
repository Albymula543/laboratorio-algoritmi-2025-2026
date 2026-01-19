#ifndef GRAPH_H
#define GRAPH_H

/**
 * @file graph.h
 * @brief Interfaccia per una implementazione di grafo sparso.
 * 
 * Questa libreria fornisce una struttura dati grafo generica che supporta:
 * - Grafi diretti e non diretti
 * - Grafi etichettati e non etichettati
 * - Nodi e etichette di tipo generico (void*)
 * 
 * L'implementazione è ottimizzata per grafi sparsi usando Hash Table.
 */

/**
 * @struct graph
 * @brief Struttura opaca che rappresenta un grafo.
 */
typedef struct graph *Graph;

/**
 * @struct edge
 * @brief Rappresenta un arco tra due nodi.
 */
typedef struct edge {
    void* source;   /**< Nodo sorgente */
    void* dest;     /**< Nodo destinazione */
    void* label;    /**< Etichetta dell'arco (NULL se non etichettato) */
} Edge;

// ============================================================================
// CREAZIONE E CONFIGURAZIONE
// ============================================================================

/**
 * @brief Crea un nuovo grafo vuoto.
 * 
 * @param labelled 1 se il grafo ha archi etichettati, 0 altrimenti
 * @param directed 1 se il grafo è diretto, 0 altrimenti
 * @param compare Funzione per confrontare due nodi (come strcmp)
 * @param hash Funzione per calcolare l'hash di un nodo
 * @return Puntatore al grafo creato, NULL in caso di errore
 * 
 * @note Complessità: O(1)
 */
Graph graph_create(int labelled, int directed, 
                   int (*compare)(const void*, const void*), 
                   unsigned long (*hash)(const void*));

/**
 * @brief Verifica se il grafo è diretto.
 * @param gr Il grafo da verificare
 * @return 1 se diretto, 0 altrimenti
 * @note Complessità: O(1)
 */
int graph_is_directed(const Graph gr);

/**
 * @brief Verifica se il grafo è etichettato.
 * @param gr Il grafo da verificare
 * @return 1 se etichettato, 0 altrimenti
 * @note Complessità: O(1)
 */
int graph_is_labelled(const Graph gr);

// ============================================================================
// GESTIONE NODI
// ============================================================================

/**
 * @brief Aggiunge un nodo al grafo.
 * 
 * @param gr Il grafo
 * @param node Puntatore al dato del nodo da aggiungere
 * @return 1 in caso di successo, 0 se il nodo esiste già o errore
 * 
 * @note Complessità: O(1) ammortizzato
 */
int graph_add_node(Graph gr, const void* node);

/**
 * @brief Verifica se un nodo esiste nel grafo.
 * 
 * @param gr Il grafo
 * @param node Puntatore al dato del nodo da cercare
 * @return 1 se il nodo esiste, 0 altrimenti
 * 
 * @note Complessità: O(1) ammortizzato
 */
int graph_contains_node(const Graph gr, const void* node);

/**
 * @brief Rimuove un nodo e tutti gli archi incidenti.
 * 
 * @param gr Il grafo
 * @param node Puntatore al dato del nodo da rimuovere
 * @return 1 in caso di successo, 0 se il nodo non esiste
 * 
 * @note Complessità: O(V) dove V è il numero di nodi
 */
int graph_remove_node(Graph gr, const void* node);

/**
 * @brief Restituisce il numero di nodi nel grafo.
 * @param gr Il grafo
 * @return Il numero di nodi
 * @note Complessità: O(1)
 */
int graph_num_nodes(const Graph gr);

/**
 * @brief Recupera tutti i nodi del grafo.
 * 
 * @param gr Il grafo
 * @return Array allocato dinamicamente di puntatori ai nodi, NULL in caso di errore
 * 
 * @note Il chiamante deve liberare la memoria con free()
 * @note Complessità: O(V)
 */
void** graph_get_nodes(const Graph gr);

// ============================================================================
// GESTIONE ARCHI
// ============================================================================

/**
 * @brief Aggiunge un arco tra due nodi.
 * 
 * Per grafi non diretti, aggiunge automaticamente l'arco inverso.
 * Se il grafo è etichettato, label non può essere NULL.
 * 
 * @param gr Il grafo
 * @param node1 Nodo sorgente
 * @param node2 Nodo destinazione
 * @param label Etichetta dell'arco (ignorata se grafo non etichettato)
 * @return 1 in caso di successo, 0 altrimenti
 * 
 * @note Complessità: O(1) ammortizzato
 */
int graph_add_edge(Graph gr, const void* node1, const void* node2, const void* label);

/**
 * @brief Verifica se un arco esiste tra due nodi.
 * 
 * @param gr Il grafo
 * @param node1 Nodo sorgente
 * @param node2 Nodo destinazione
 * @return 1 se l'arco esiste, 0 altrimenti
 * 
 * @note Complessità: O(1) ammortizzato
 */
int graph_contains_edge(const Graph gr, const void* node1, const void* node2);

/**
 * @brief Rimuove un arco tra due nodi.
 * 
 * @param gr Il grafo
 * @param node1 Nodo sorgente
 * @param node2 Nodo destinazione
 * @return 1 in caso di successo, 0 se l'arco non esiste
 * 
 * @note Complessità: O(1) ammortizzato
 */
int graph_remove_edge(Graph gr, const void* node1, const void* node2);

/**
 * @brief Restituisce il numero totale di archi.
 * 
 * Per grafi non diretti, conta ogni connessione una sola volta.
 * 
 * @param gr Il grafo
 * @return Il numero di archi
 * 
 * @note Complessità: O(1)
 */
int graph_num_edges(const Graph gr);

/**
 * @brief Recupera tutti gli archi del grafo.
 * 
 * @param gr Il grafo
 * @return Array allocato dinamicamente di puntatori a Edge, NULL in caso di errore
 * 
 * @note Il chiamante deve liberare la memoria
 * @note Complessità: O(V + E)
 */
Edge** graph_get_edges(const Graph gr);

/**
 * @brief Recupera l'etichetta di un arco.
 * 
 * @param gr Il grafo
 * @param node1 Nodo sorgente
 * @param node2 Nodo destinazione
 * @return Puntatore all'etichetta, NULL se non trovata o grafo non etichettato
 * 
 * @note Complessità: O(1) ammortizzato
 */
void* graph_get_label(const Graph gr, const void* node1, const void* node2);

// ============================================================================
// ADIACENZA
// ============================================================================

/**
 * @brief Recupera i nodi adiacenti a un dato nodo.
 * 
 * @param gr Il grafo
 * @param node Il nodo di cui trovare i vicini
 * @return Array allocato dinamicamente di puntatori ai nodi adiacenti
 * 
 * @note Il chiamante deve liberare la memoria
 * @note Complessità: O(1) ammortizzato (per grafi sparsi)
 */
void** graph_get_neighbours(const Graph gr, const void* node);

/**
 * @brief Restituisce il numero di nodi adiacenti.
 * 
 * @param gr Il grafo
 * @param node Il nodo di cui contare i vicini
 * @return Il grado del nodo (out-degree per grafi diretti)
 * 
 * @note Complessità: O(1)
 */
int graph_num_neighbours(const Graph gr, const void* node);

// ============================================================================
// DISTRUZIONE
// ============================================================================

/**
 * @brief Libera tutta la memoria allocata per il grafo.
 * 
 * @param gr Il grafo da distruggere
 * 
 * @note I dati dei nodi e delle etichette NON vengono liberati
 *       (devono essere gestiti dal chiamante)
 */
void graph_free(Graph gr);

#endif
