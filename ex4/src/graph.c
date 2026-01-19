#include "graph.h"
#include "hash_table.h"
#include <stdlib.h>

/**
 * @brief Dati interni per ogni nodo del grafo.
 * 
 * Ogni nodo mantiene la propria lista di adiacenza implementata
 * come Hash Table per garantire O(1) nelle operazioni di ricerca archi.
 */
struct node_data {
    void *node_key;        /**< Puntatore al dato del nodo */
    HashTable *adj_table;  /**< Hash Table: nodo_dest -> etichetta */
};

/**
 * @brief Chiave composita per tracciare archi nei grafi non diretti.
 * 
 * Necessaria per evitare duplicati quando iteriamo gli archi:
 * in un grafo non diretto, l'arco (A,B) e (B,A) sono lo stesso arco.
 */
struct edge_key {
    const void *src;       /**< Nodo sorgente */
    const void *dest;      /**< Nodo destinazione */
    int (*compare)(const void *, const void *);  /**< Funzione compare */
    unsigned long (*hash)(const void *);         /**< Funzione hash */
};

/**
 * @brief Confronta due edge_key per uguaglianza.
 * 
 * Due chiavi sono uguali se rappresentano lo stesso arco diretto.
 * 
 * @param a Prima chiave
 * @param b Seconda chiave
 * @return 0 se uguali, non-zero altrimenti
 */
static int edge_key_compare(const void *a, const void *b) {
    const struct edge_key *ea = (const struct edge_key *)a;
    const struct edge_key *eb = (const struct edge_key *)b;
    
    // Devono usare la stessa funzione compare
    if (ea->compare != eb->compare)
        return 1;
    
    // Confrontiamo src e dest usando la compare fornita
    if (ea->compare(ea->src, eb->src) != 0)
        return 1;
    if (ea->compare(ea->dest, eb->dest) != 0)
        return 1;
    
    return 0;  // Uguali
}

/**
 * @brief Calcola hash di una edge_key.
 * 
 * Combina gli hash dei due nodi usando XOR e bit shifting
 * per ridurre collisioni.
 * 
 * @param key Puntatore alla edge_key
 * @return Valore hash
 */
static unsigned long edge_key_hash(const void *key) {
    const struct edge_key *ek = (const struct edge_key *)key;
    unsigned long h1 = ek->hash(ek->src);
    unsigned long h2 = ek->hash(ek->dest);
    
    // Formula di combinazione hash (da boost::hash_combine)
    return h1 ^ (h2 + 0x9e3779b9UL + (h1 << 6) + (h1 >> 2));
}

/**
 * @brief Struttura principale del grafo.
 * 
 * Implementazione "Hash Table di Hash Table":
 * - node_table: mappa ogni nodo ai suoi dati (struct node_data)
 * - Ogni node_data contiene adj_table: mappa vicini -> etichette
 */
struct graph {
    int directed;          /**< 1 se diretto, 0 altrimenti */
    int labelled;          /**< 1 se etichettato, 0 altrimenti */
    int num_nodes;         /**< Contatore nodi */
    int num_edges;         /**< Contatore archi */
    HashTable *node_table; /**< HT principale: nodo -> node_data* */
    
    // Function pointers per operare sui nodi
    int (*compare)(const void *, const void *);
    unsigned long (*hash)(const void *);
};

// TODO: Implementare le funzioni dell'interfaccia
