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

/**
 * @brief Aggiunge un arco tra due nodi.
 * 
 * Per grafi non diretti, aggiunge automaticamente l'arco inverso.
 * Gestisce correttamente aggiornamenti di label su archi esistenti.
 * 
 * @param gr Il grafo
 * @param node1 Nodo sorgente
 * @param node2 Nodo destinazione
 * @param label Etichetta dell'arco (NULL solo per grafi non etichettati)
 * @return 1 se successo, 0 se arco già esiste o errore
 */
int graph_add_edge(Graph gr, const void *node1, const void *node2,
                   const void *label) {
    // Validazione input
    if (gr == NULL || node1 == NULL || node2 == NULL)
        return 0;
    
    // VINCOLO: grafi etichettati richiedono label != NULL
    if (gr->labelled && label == NULL)
        return 0;
    
    // Recupera i node_data dei due nodi
    struct node_data *nd1 = 
        (struct node_data *)hash_table_get(gr->node_table, node1);
    struct node_data *nd2 = 
        (struct node_data *)hash_table_get(gr->node_table, node2);
    
    // Entrambi i nodi devono esistere
    if (nd1 == NULL || nd2 == NULL)
        return 0;
    
    // Prepara label finale (forza NULL se grafo non etichettato)
    void *final_label = (void *)label;
    if (!gr->labelled) {
        final_label = NULL;
    }
    
    // Controlla se l'arco esiste già
    int already_exists = hash_table_contains_key(nd1->adj_table, node2);
    
    if (already_exists) {
        // Arco esiste: aggiorna label se grafo etichettato
        if (gr->labelled) {
            hash_table_put(nd1->adj_table, node2, final_label);
            
            // Se non diretto, aggiorna anche l'arco inverso
            if (!gr->directed) {
                hash_table_put(nd2->adj_table, node1, final_label);
            }
        }
        // Restituisce 0 perché l'arco esisteva già (non è una nuova aggiunta)
        return 0;
    }
    
    // Crea il nuovo arco: node1 → node2
    hash_table_put(nd1->adj_table, node2, final_label);
    
    // Se grafo non diretto, crea anche arco inverso: node2 → node1
    if (!gr->directed) {
        hash_table_put(nd2->adj_table, node1, final_label);
    }
    
    // Incrementa contatore archi (solo una volta anche per grafi non diretti)
    gr->num_edges++;
    
    return 1;
}

/**
 * @brief Verifica se un arco esiste tra due nodi.
 * 
 * Sfrutta la Hash Table di adiacenza per ricerca O(1).
 * 
 * @param gr Il grafo
 * @param node1 Nodo sorgente
 * @param node2 Nodo destinazione
 * @return 1 se l'arco esiste, 0 altrimenti
 */
int graph_contains_edge(const Graph gr, const void *node1, const void *node2) {
    if (gr == NULL || node1 == NULL || node2 == NULL)
        return 0;
    
    // Recupera node_data del nodo sorgente
    struct node_data *nd1 = 
        (struct node_data *)hash_table_get(gr->node_table, node1);
    
    if (nd1 == NULL)
        return 0;
    
    // Cerca node2 nella adj_table di node1
    return hash_table_contains_key(nd1->adj_table, node2);
}

/**
 * @brief Rimuove un arco tra due nodi.
 * 
 * Per grafi non diretti, rimuove automaticamente anche l'arco inverso.
 * 
 * @param gr Il grafo
 * @param node1 Nodo sorgente
 * @param node2 Nodo destinazione
 * @return 1 se successo, 0 se arco non esiste
 */
int graph_remove_edge(Graph gr, const void *node1, const void *node2) {
    if (gr == NULL || node1 == NULL || node2 == NULL)
        return 0;
    
    // Recupera node_data del nodo sorgente
    struct node_data *nd1 = 
        (struct node_data *)hash_table_get(gr->node_table, node1);
    
    if (nd1 == NULL)
        return 0;
    
    // Verifica che l'arco esista
    if (!hash_table_contains_key(nd1->adj_table, node2))
        return 0;
    
    // Rimuove arco: node1 → node2
    hash_table_remove(nd1->adj_table, node2);
    
    // Se grafo non diretto, rimuove anche arco inverso: node2 → node1
    if (!gr->directed) {
        struct node_data *nd2 = 
            (struct node_data *)hash_table_get(gr->node_table, node2);
        
        if (nd2 == NULL)
            return 0;
        
        hash_table_remove(nd2->adj_table, node1);
    }
    
    // Decrementa contatore archi
    gr->num_edges--;
    
    return 1;
}

/**
 * @brief Restituisce il numero totale di archi nel grafo.
 * 
 * Per grafi non diretti, ogni connessione è contata una sola volta.
 * 
 * @param gr Il grafo
 * @return Numero di archi
 */
int graph_num_edges(const Graph gr) {
    if (gr == NULL)
        return 0;
    return gr->num_edges;
}

/**
 * @brief Recupera l'etichetta di un arco.
 * 
 * Restituisce NULL se:
 * - Il grafo non è etichettato
 * - L'arco non esiste
 * - Uno dei nodi non esiste
 * 
 * @param gr Il grafo
 * @param node1 Nodo sorgente
 * @param node2 Nodo destinazione
 * @return Puntatore all'etichetta, NULL se non disponibile
 */
void *graph_get_label(const Graph gr, const void *node1, const void *node2) {
    // Se grafo non etichettato, restituisce sempre NULL
    if (gr == NULL || gr->labelled == 0 || node1 == NULL || node2 == NULL)
        return NULL;
    
    // Recupera node_data del nodo sorgente
    struct node_data *nd1 = 
        (struct node_data *)hash_table_get(gr->node_table, node1);
    
    if (nd1 == NULL)
        return NULL;
    
    // Recupera label dalla adj_table
    return hash_table_get(nd1->adj_table, node2);
}

/**
 * @brief Recupera i nodi adiacenti a un dato nodo.
 * 
 * Delega direttamente alla Hash Table di adiacenza che restituisce
 * tutte le chiavi (i vicini).
 * 
 * @param gr Il grafo
 * @param node Il nodo di cui trovare i vicini
 * @return Array allocato dinamicamente di puntatori ai nodi vicini, NULL se errore
 */
void **graph_get_neighbours(const Graph gr, const void *node) {
    if (gr == NULL || node == NULL)
        return NULL;
    
    // Recupera node_data del nodo
    struct node_data *nd = 
        (struct node_data *)hash_table_get(gr->node_table, node);
    
    if (nd == NULL)
        return NULL;
    
    // Restituisce tutte le chiavi della adj_table (i vicini)
    return hash_table_keyset(nd->adj_table);
}

/**
 * @brief Restituisce il numero di nodi adiacenti.
 * 
 * Equivale al grado del nodo (out-degree per grafi diretti).
 * 
 * @param gr Il grafo
 * @param node Il nodo
 * @return Numero di vicini
 */
int graph_num_neighbours(const Graph gr, const void *node) {
    if (gr == NULL || node == NULL)
        return 0;
    
    struct node_data *nd = 
        (struct node_data *)hash_table_get(gr->node_table, node);
    
    if (nd == NULL)
        return 0;
    
    // Restituisce la size della adj_table
    return hash_table_size(nd->adj_table);
}

/**
 * @brief Libera la memoria allocata per le chiavi di archi in grafi non diretti.
 * 
 * Funzione helper per graph_get_edges() che gestisce la deallocation
 * delle edge_key create durante l'iterazione.
 * 
 * @param seen Hash Table contenente le edge_key allocate
 */
static void free_edge_keys(HashTable *seen) {
    if (!seen)
        return;
    
    int count = hash_table_size(seen);
    void **keys = hash_table_keyset(seen);
    
    if (keys) {
        for (int i = 0; i < count; i++) {
            free(keys[i]);
        }
        free(keys);
    }
    
    hash_table_free(seen);
}

/**
 * @brief Recupera tutti gli archi del grafo.
 * 
 * Per grafi non diretti, ogni connessione viene restituita UNA SOLA VOLTA
 * (evita duplicati come {A,B} e {B,A}).
 * 
 * Algoritmo:
 * 1. Itera tutti i nodi
 * 2. Per ogni nodo, itera la sua adj_table
 * 3. Per grafi non diretti, usa una Hash Table "seen" per tracciare
 *    archi già visitati e evitare duplicati
 * 
 * @param gr Il grafo
 * @return Array di puntatori a Edge, NULL se errore
 * 
 * @note Il chiamante deve liberare:
 *       - Ogni edges[i] (struct Edge)
 *       - L'array edges stesso
 */
Edge **graph_get_edges(const Graph gr) {
    if (gr == NULL)
        return NULL;
    
    // Alloca array per contenere tutti gli archi
    Edge **edges = (Edge **)malloc(sizeof(Edge *) * gr->num_edges);
    if (edges == NULL)
        return NULL;
    
    // Recupera tutti i nodi del grafo
    void **nodes = hash_table_keyset(gr->node_table);
    if (nodes == NULL && gr->num_nodes > 0) {
        free(edges);
        return NULL;
    }
    
    // Hash Table per tracciare archi già visti (solo grafi non diretti)
    HashTable *seen = NULL;
    if (!gr->directed) {
        seen = hash_table_create(edge_key_compare, edge_key_hash);
        if (seen == NULL) {
            free(nodes);
            free(edges);
            return NULL;
        }
    }
    
    int edge_idx = 0;  // Indice nell'array edges
    
    // Itera tutti i nodi
    for (int j = 0; j < gr->num_nodes; j++) {
        void *src = nodes[j];
        
        // Recupera node_data del nodo corrente
        struct node_data *nd = 
            (struct node_data *)hash_table_get(gr->node_table, src);
        
        if (nd == NULL)
            continue;
        
        // Recupera tutti i vicini di questo nodo
        void **neighbours = hash_table_keyset(nd->adj_table);
        int num_neigh = hash_table_size(nd->adj_table);
        
        // Itera i vicini (archi uscenti da src)
        for (int k = 0; k < num_neigh; k++) {
            void *dest = neighbours[k];
            
            // Per grafi non diretti, controlla se abbiamo già visto questo arco
            if (!gr->directed) {
                // Crea chiavi per entrambe le direzioni
                struct edge_key key = {src, dest, gr->compare, gr->hash};
                struct edge_key rev = {dest, src, gr->compare, gr->hash};
                
                // Se abbiamo già visto (src→dest) o (dest→src), salta
                if (hash_table_contains_key(seen, &key) ||
                    hash_table_contains_key(seen, &rev)) {
                    continue;
                }
                
                // Marca questo arco come visto
                struct edge_key *stored_key = 
                    (struct edge_key *)malloc(sizeof(struct edge_key));
                
                if (stored_key == NULL) {
                    // Cleanup su errore allocazione
                    free(neighbours);
                    free(nodes);
                    for (int x = 0; x < edge_idx; x++) {
                        free(edges[x]);
                    }
                    free(edges);
                    free_edge_keys(seen);
                    return NULL;
                }
                
                *stored_key = key;
                hash_table_put(seen, stored_key, stored_key);
            }
            
            // Crea struct Edge per questo arco
            edges[edge_idx] = (Edge *)malloc(sizeof(Edge));
            if (edges[edge_idx] == NULL) {
                // Cleanup su errore allocazione
                for (int x = 0; x < edge_idx; x++) {
                    free(edges[x]);
                }
                free(neighbours);
                free(nodes);
                free(edges);
                free_edge_keys(seen);
                return NULL;
            }
            
            // Popola i campi della Edge
            edges[edge_idx]->source = src;
            edges[edge_idx]->dest = dest;
            edges[edge_idx]->label = hash_table_get(nd->adj_table, dest);
            
            edge_idx++;
        }
        
        free(neighbours);
    }
    
    free(nodes);
    free_edge_keys(seen);
    
    return edges;
}

/**
 * @brief Rimuove un nodo dal grafo e tutti gli archi incidenti.
 * 
 * Algoritmo:
 * 1. Rimuove tutti gli archi ENTRANTI nel nodo (da altri nodi verso questo)
 * 2. Per grafi diretti: aggiorna contatore archi per archi USCENTI
 * 3. Libera la adj_table del nodo
 * 4. Rimuove il nodo dalla node_table principale
 * 
 * Complessità: O(V) perché deve iterare tutti i nodi per trovare archi entranti
 * 
 * @param gr Il grafo
 * @param node Il nodo da rimuovere
 * @return 1 se successo, 0 se nodo non esiste
 */
int graph_remove_node(Graph gr, const void *node) {
    if (gr == NULL || node == NULL)
        return 0;
    
    // Verifica che il nodo esista
    struct node_data *nd = 
        (struct node_data *)hash_table_get(gr->node_table, node);
    
    if (nd == NULL)
        return 0;
    
    // FASE 1: Rimuove tutti gli archi ENTRANTI nel nodo
    // Dobbiamo iterare TUTTI i nodi per trovare chi punta a questo nodo
    void **nodes = hash_table_keyset(gr->node_table);
    
    if (nodes != NULL) {
        for (int i = 0; i < gr->num_nodes; i++) {
            void *other_node = nodes[i];
            
            // Salta il nodo stesso (evita self-loop check)
            if (gr->compare(other_node, node) == 0)
                continue;
            
            // Se other_node ha un arco verso il nodo da rimuovere, eliminalo
            if (graph_contains_edge(gr, other_node, node)) {
                graph_remove_edge(gr, other_node, node);
            }
        }
        free(nodes);
    }
    
    // FASE 2: Per grafi DIRETTI, aggiorna contatore per archi USCENTI
    // (Per grafi non diretti, gli archi uscenti sono già stati rimossi
    //  nella fase 1 tramite graph_remove_edge che gestisce la simmetria)
    if (gr->directed) {
        int out_edges = hash_table_size(nd->adj_table);
        gr->num_edges -= out_edges;
    }
    
    // FASE 3: Libera la adj_table del nodo
    hash_table_free(nd->adj_table);
    
    // FASE 4: Libera il node_data
    free(nd);
    
    // FASE 5: Rimuove il nodo dalla Hash Table principale
    hash_table_remove(gr->node_table, node);
    
    // FASE 6: Decrementa contatore nodi
    gr->num_nodes--;
    
    return 1;
}

/**
 * @brief Libera tutta la memoria allocata per il grafo.
 * 
 * Algoritmo di distruzione in 4 fasi:
 * 1. Recupera tutti i nodi del grafo
 * 2. Per ogni nodo, libera la sua adj_table e il suo node_data
 * 3. Libera l'array dei nodi
 * 4. Libera la node_table principale
 * 5. Libera la struttura graph
 * 
 * IMPORTANTE: Questa funzione NON libera i dati dei nodi o delle etichette,
 * solo le strutture interne del grafo. Il chiamante è responsabile
 * della gestione memoria di nodi ed etichette.
 * 
 * @param gr Il grafo da distruggere
 * 
 * @note Complessità: O(V) dove V = numero di nodi
 */
void graph_free(Graph gr) {
    if (gr == NULL)
        return;
    
    // FASE 1: Recupera tutti i nodi
    void **nodes = hash_table_keyset(gr->node_table);
    
    // FASE 2: Libera strutture interne di ogni nodo
    if (nodes != NULL) {
        for (int i = 0; i < gr->num_nodes; i++) {
            void *current_node_key = nodes[i];
            
            // Recupera il node_data associato al nodo
            struct node_data *nd = 
                (struct node_data *)hash_table_get(gr->node_table, current_node_key);
            
            if (nd != NULL) {
                // Libera la Hash Table di adiacenza
                hash_table_free(nd->adj_table);
                
                // Libera il node_data stesso
                free(nd);
            }
        }
        
        // FASE 3: Libera l'array di nodi
        free(nodes);
    }
    
    // FASE 4: Libera la Hash Table principale
    hash_table_free(gr->node_table);
    
    // FASE 5: Libera la struttura graph
    free(gr);
}

int graph_add_node(Graph *gr, const void *node) {
    if (!gr || !node) return 0;
    
    // Check if node already exists
    if (hashtable_contains_key(gr->nodes, node)) {
        return 0; // Node already exists
    }
    
    // Create adjacency list for this node
    HashTable *adj_list = hashtable_create(gr->compare, gr->hash);
    if (!adj_list) return 0;
    
    // Add node -> adjacency list mapping
    hashtable_put(gr->nodes, node, adj_list);
    gr->num_nodes++;
    
    return 1;
}

int graph_contains_node(const Graph *gr, const void *node) {
    if (!gr || !node) return 0;
    return hashtable_contains_key(gr->nodes, node);
}

int graph_remove_node(Graph *gr, const void *node) {
    if (!gr || !node) return 0;
    
    /* Verifica se il nodo esiste */
    if (!hashtable_contains_key(gr->nodes, node)) {
        return 0; /* Il nodo non esiste */
    }
    
    /* Ottieni la lista di adiacenza del nodo da rimuovere */
    HashTable *adj_list = (HashTable *)hashtable_get(gr->nodes, node);
    
    /* Rimuovi tutti gli archi uscenti da questo nodo */
    void **neighbors = hashtable_keyset(adj_list);
    int num_neighbors = hashtable_size(adj_list);
    
    for (int i = 0; i < num_neighbors; i++) {
        gr->num_edges--;
    }
    free(neighbors);
    hashtable_free(adj_list);
    
    /* Rimuovi tutti gli archi entranti verso questo nodo (da altri nodi) */
    void **all_nodes = hashtable_keyset(gr->nodes);
    int total_nodes = hashtable_size(gr->nodes);
    
    for (int i = 0; i < total_nodes; i++) {
        if (gr->compare(all_nodes[i], node) == 0) continue; /* Salta il nodo stesso */
        
        HashTable *other_adj = (HashTable *)hashtable_get(gr->nodes, all_nodes[i]);
        if (hashtable_contains_key(other_adj, node)) {
            hashtable_remove(other_adj, node);
            gr->num_edges--;
        }
    }
    free(all_nodes);
    
    /* Rimuovi il nodo dal grafo */
    hashtable_remove(gr->nodes, node);
    gr->num_nodes--;
    
    return 1;
}

int graph_add_edge(Graph *gr, const void *node1, const void *node2, const void *label) {
    if (!gr || !node1 || !node2) return 0;
    
    /* Verifica che entrambi i nodi esistano */
    if (!hashtable_contains_key(gr->nodes, node1) || 
        !hashtable_contains_key(gr->nodes, node2)) {
        return 0;
    }
    
    /* Verifica vincoli sulle etichette */
    if (gr->labelled && label == NULL) {
        return 0; /* Grafo etichettato richiede etichetta non NULL */
    }
    if (!gr->labelled) {
        label = NULL; /* Forza label a NULL per grafi non etichettati */
    }
    
    /* Ottieni la lista di adiacenza del nodo sorgente */
    HashTable *adj_list = (HashTable *)hashtable_get(gr->nodes, node1);
    
    /* Verifica se l'arco esiste già */
    if (hashtable_contains_key(adj_list, node2)) {
        return 0; /* Arco già esistente */
    }
    
    /* Aggiungi l'arco node1 -> node2 con etichetta */
    hashtable_put(adj_list, node2, (void *)label);
    gr->num_edges++;
    
    /* Se il grafo è non diretto, aggiungi anche node2 -> node1 */
    if (!gr->directed) {
        HashTable *adj_list_reverse = (HashTable *)hashtable_get(gr->nodes, node2);
        hashtable_put(adj_list_reverse, node1, (void *)label);
        /* NON incrementare num_edges per il reverse (conta solo connessioni uniche) */
    }
    
    return 1;
}

int graph_contains_edge(const Graph *gr, const void *node1, const void *node2) {
    if (!gr || !node1 || !node2) return 0;
    
    /* Verifica che il nodo sorgente esista */
    if (!hashtable_contains_key(gr->nodes, node1)) return 0;
    
    /* Ottieni la lista di adiacenza */
    HashTable *adj_list = (HashTable *)hashtable_get(gr->nodes, node1);
    
    /* Verifica se node2 è nella lista di adiacenza di node1 */
    return hashtable_contains_key(adj_list, node2);
}

int graph_remove_edge(Graph *gr, const void *node1, const void *node2) {
    if (!gr || !node1 || !node2) return 0;
    
    /* Verifica che entrambi i nodi esistano */
    if (!hashtable_contains_key(gr->nodes, node1) || 
        !hashtable_contains_key(gr->nodes, node2)) {
        return 0;
    }
    
    /* Ottieni la lista di adiacenza del nodo sorgente */
    HashTable *adj_list = (HashTable *)hashtable_get(gr->nodes, node1);
    
    /* Verifica se l'arco esiste */
    if (!hashtable_contains_key(adj_list, node2)) {
        return 0; /* L'arco non esiste */
    }
    
    /* Rimuovi l'arco node1 -> node2 */
    hashtable_remove(adj_list, node2);
    gr->num_edges--;
    
    /* Se il grafo è non diretto, rimuovi anche node2 -> node1 */
    if (!gr->directed) {
        HashTable *adj_list_reverse = (HashTable *)hashtable_get(gr->nodes, node2);
        hashtable_remove(adj_list_reverse, node1);
        /* NON decrementare num_edges per il reverse */
    }
    
    return 1;
}

void *graph_get_label(const Graph *gr, const void *node1, const void *node2) {
    if (!gr || !node1 || !node2) return NULL;
    
    /* Verifica che il nodo sorgente esista */
    if (!hashtable_contains_key(gr->nodes, node1)) return NULL;
    
    /* Ottieni la lista di adiacenza */
    HashTable *adj_list = (HashTable *)hashtable_get(gr->nodes, node1);
    
    /* Verifica che l'arco esista */
    if (!hashtable_contains_key(adj_list, node2)) return NULL;
    
    /* Restituisci l'etichetta (può essere NULL per grafi non etichettati) */
    return hashtable_get(adj_list, node2);
}

int graph_num_edges(const Graph *gr) {
    if (!gr) return 0;
    return gr->num_edges;
}

Edge *graph_get_edges(const Graph *gr) {
    if (!gr) return NULL;
    
    /* Alloca array di archi */
    Edge *edges = (Edge *)malloc(gr->num_edges * sizeof(Edge));
    if (!edges) return NULL;
    
    int edge_idx = 0;
    
    /* Ottieni tutti i nodi */
    void **nodes = hashtable_keyset(gr->nodes);
    int num_nodes = hashtable_size(gr->nodes);
    
    /* Itera su tutti i nodi */
    for (int i = 0; i < num_nodes; i++) {
        void *source = nodes[i];
        HashTable *adj_list = (HashTable *)hashtable_get(gr->nodes, source);
        
        /* Ottieni tutti i vicini */
        void **neighbors = hashtable_keyset(adj_list);
        int num_neighbors = hashtable_size(adj_list);
        
        for (int j = 0; j < num_neighbors; j++) {
            void *dest = neighbors[j];
            
            /* Per grafi non diretti, evita duplicati (aggiungi solo se source < dest) */
            if (!gr->directed && gr->compare(source, dest) > 0) {
                continue;
            }
            
            /* Crea arco */
            edges[edge_idx].source = source;
            edges[edge_idx].dest = dest;
            edges[edge_idx].label = hashtable_get(adj_list, dest);
            edge_idx++;
        }
        
        free(neighbors);
    }
    
    free(nodes);
    return edges;
}

void **graph_get_neighbours(const Graph *gr, const void *node) {
    if (!gr || !node) return NULL;
    
    /* Verifica che il nodo esista */
    if (!hashtable_contains_key(gr->nodes, node)) return NULL;
    
    /* Ottieni la lista di adiacenza */
    HashTable *adj_list = (HashTable *)hashtable_get(gr->nodes, node);
    
    /* Restituisci le chiavi (vicini) - complessità O(1) assumendo hash efficiente */
    return hashtable_keyset(adj_list);
}

int graph_num_neighbours(const Graph *gr, const void *node) {
    if (!gr || !node) return 0;
    
    /* Verifica che il nodo esista */
    if (!hashtable_contains_key(gr->nodes, node)) return 0;
    
    /* Ottieni la lista di adiacenza */
    HashTable *adj_list = (HashTable *)hashtable_get(gr->nodes, node);
    
    /* Restituisci il numero di vicini - complessità O(1) */
    return hashtable_size(adj_list);
}

int graph_num_nodes(const Graph *gr) {
    if (!gr) return 0;
    return gr->num_nodes;
}

void **graph_get_nodes(const Graph *gr) {
    if (!gr) return NULL;
    
    /* Restituisci tutte le chiavi della hash table dei nodi - complessità O(N) */
    return hashtable_keyset(gr->nodes);
}

void graph_free(Graph *gr) {
    if (!gr) return;
    
    /* Ottieni tutti i nodi */
    void **nodes = hashtable_keyset(gr->nodes);
    int num_nodes = hashtable_size(gr->nodes);
    
    /* Libera tutte le liste di adiacenza */
    for (int i = 0; i < num_nodes; i++) {
        HashTable *adj_list = (HashTable *)hashtable_get(gr->nodes, nodes[i]);
        hashtable_free(adj_list);
    }
    
    free(nodes);
    
    /* Libera la hash table principale */
    hashtable_free(gr->nodes);
    
    /* Libera la struttura grafo */
    free(gr);
}
