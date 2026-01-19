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

/**
 * @brief Crea un nuovo grafo vuoto.
 * 
 * Alloca la struttura principale e inizializza la Hash Table dei nodi.
 * 
 * @param labelled 1 se etichettato
 * @param directed 1 se diretto
 * @param compare Funzione per confrontare nodi
 * @param hash Funzione per calcolare hash dei nodi
 * @return Puntatore al grafo, NULL se allocazione fallisce
 */
Graph graph_create(int labelled, int directed,
                   int (*compare)(const void *, const void *),
                   unsigned long (*hash)(const void *)) {
    // Allocazione struttura principale
    Graph gr = (Graph)malloc(sizeof(struct graph));
    if (gr == NULL) {
        return NULL;
    }
    
    // Inizializzazione campi
    gr->directed = directed;
    gr->labelled = labelled;
    gr->num_nodes = 0;
    gr->num_edges = 0;
    gr->compare = compare;
    gr->hash = hash;
    
    // Creazione Hash Table principale per i nodi
    gr->node_table = hash_table_create(compare, hash);
    if (gr->node_table == NULL) {
        // Fallback: libera il grafo se HT fallisce
        free(gr);
        return NULL;
    }
    
    return gr;
}

/**
 * @brief Verifica se il grafo è diretto.
 * 
 * @param gr Il grafo
 * @return 1 se diretto, 0 altrimenti
 */
int graph_is_directed(const Graph gr) {
    return gr ? gr->directed : 0;
}

/**
 * @brief Verifica se il grafo è etichettato.
 * 
 * @param gr Il grafo
 * @return 1 se etichettato, 0 altrimenti
 */
int graph_is_labelled(const Graph gr) {
    return gr ? gr->labelled : 0;
}

/**
 * @brief Aggiunge un nodo al grafo.
 * 
 * Crea una nuova entry nella Hash Table principale e alloca
 * una Hash Table di adiacenza vuota per il nodo.
 * 
 * @param gr Il grafo
 * @param node Puntatore al dato del nodo
 * @return 1 se successo, 0 se nodo già presente o errore
 */
int graph_add_node(Graph gr, const void *node) {
    if (gr == NULL || node == NULL)
        return 0;
    
    // Controlla se il nodo esiste già
    if (hash_table_contains_key(gr->node_table, node))
        return 0;
    
    // Alloca struct node_data per il nuovo nodo
    struct node_data *nd = (struct node_data *)malloc(sizeof(struct node_data));
    if (nd == NULL)
        return 0;
    
    nd->node_key = (void *)node;
    
    // Crea Hash Table di adiacenza per questo nodo
    nd->adj_table = hash_table_create(gr->compare, gr->hash);
    if (nd->adj_table == NULL) {
        free(nd);
        return 0;
    }
    
    // Inserisce nella Hash Table principale
    hash_table_put(gr->node_table, node, nd);
    gr->num_nodes++;
    
    return 1;
}

/**
 * @brief Verifica se un nodo esiste nel grafo.
 * 
 * Sfrutta la Hash Table per ricerca O(1).
 * 
 * @param gr Il grafo
 * @param node Nodo da cercare
 * @return 1 se presente, 0 altrimenti
 */
int graph_contains_node(const Graph gr, const void *node) {
    if (gr == NULL || node == NULL)
        return 0;
    
    return hash_table_contains_key(gr->node_table, node);
}

/**
 * @brief Restituisce il numero di nodi nel grafo.
 * 
 * @param gr Il grafo
 * @return Numero di nodi
 */
int graph_num_nodes(const Graph gr) {
    if (gr == NULL)
        return 0;
    return gr->num_nodes;
}

/**
 * @brief Recupera tutti i nodi del grafo.
 * 
 * Delega alla Hash Table che restituisce tutte le chiavi.
 * 
 * @param gr Il grafo
 * @return Array di puntatori ai nodi, NULL se errore
 */
void **graph_get_nodes(const Graph gr) {
    if (gr == NULL)
        return NULL;
    
    return hash_table_keyset(gr->node_table);
}
