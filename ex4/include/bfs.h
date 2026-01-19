#ifndef BFS_H
#define BFS_H

#include "graph.h"

/**
 * @file bfs.h
 * @brief Interfaccia per Breadth-First Search (BFS) su grafi generici.
 * 
 * Questo modulo implementa l'algoritmo di visita in ampiezza (BFS),
 * uno degli algoritmi fondamentali della teoria dei grafi.
 * 
 * BFS esplora il grafo "a livelli":
 * - Livello 0: nodo di partenza
 * - Livello 1: tutti i vicini del nodo di partenza
 * - Livello 2: tutti i vicini dei nodi di livello 1 (non già visitati)
 * - E così via...
 * 
 * Proprietà dell'algoritmo:
 * - Complessità temporale: O(V + E)
 * - Complessità spaziale: O(V)
 * - Trova il percorso più breve (in numero di archi) tra due nodi
 * - Visita tutti i nodi raggiungibili dal nodo di partenza
 * 
 * Applicazioni:
 * - Calcolo distanze minime in grafi non pesati
 * - Test di connessione tra nodi
 * - Identificazione componenti connesse
 * - Web crawling (crawl per livelli di link)
 * - Social network analysis (amici, amici di amici, ecc.)
 */

/**
 * @brief Esegue una visita in ampiezza (BFS) del grafo partendo da un nodo.
 * 
 * L'algoritmo visita tutti i nodi raggiungibili dal nodo di partenza
 * seguendo un ordine BFS (breadth-first, in ampiezza).
 * 
 * Algoritmo:
 * 1. Inizializza una coda con il nodo di partenza
 * 2. Marca il nodo di partenza come visitato
 * 3. Finché la coda non è vuota:
 *    a. Estrai un nodo dalla coda
 *    b. Aggiungi il nodo all'ordine di visita
 *    c. Per ogni vicino non visitato:
 *       - Marcalo come visitato
 *       - Aggiungilo alla coda
 * 
 * Esempio:
 * @code
 * Graph g = graph_create(0, 0, cmp_int, hash_int);
 * // Aggiungi nodi e archi...
 * 
 * void **order = breadth_first_visit(g, start_node, cmp_int, hash_int);
 * 
 * // order[0] = start_node
 * // order[1] = primo vicino di start_node
 * // order[2] = secondo vicino di start_node
 * // ...
 * // order[n] = NULL (terminatore)
 * 
 * // Usa l'ordine di visita
 * for (int i = 0; order[i] != NULL; i++) {
 *     printf("Visitato: %d\n", *(int*)order[i]);
 * }
 * 
 * free(order);  // Libera la memoria
 * @endcode
 * 
 * @param gr Il grafo da visitare
 * @param start Il nodo di partenza per la visita
 * @param compare Funzione per confrontare nodi (per la Hash Table dei visitati)
 * @param hash Funzione per calcolare hash dei nodi (per la Hash Table dei visitati)
 * 
 * @return Array NULL-terminated di puntatori ai nodi nell'ordine di visita BFS.
 *         Restituisce NULL in caso di errore o se start non è nel grafo.
 *         Il chiamante è responsabile di liberare la memoria con free().
 * 
 * @note Complessità temporale: O(V + E) dove V = nodi, E = archi
 * @note Complessità spaziale: O(V) per la coda e la Hash Table dei visitati
 * @note Per grafi non connessi, visita solo la componente connessa contenente start
 * @note L'ordine dei vicini dipende dall'ordine restituito da graph_get_neighbours()
 * 
 * @warning Se il grafo viene modificato durante la visita, il comportamento
 *          è indefinito (non thread-safe).
 */
void **breadth_first_visit(Graph gr, void *start,
                           int (*compare)(const void *, const void *),
                           unsigned long (*hash)(const void *));

#endif
