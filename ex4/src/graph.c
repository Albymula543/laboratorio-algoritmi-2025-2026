#include "graph.h"
#include "hash_table.h"
#include <stdlib.h>
#include <string.h>

/**
 * @brief Struttura interna del grafo.
 * Implementa un grafo sparse usando hash table di hash table.
 */
struct graph {
    int directed;      /* 1 se diretto, 0 se non diretto */
    int labelled;      /* 1 se etichettato, 0 altrimenti */
    int num_nodes;     /* Numero di nodi */
    int num_edges;     /* Numero di archi */
    HashTable *nodes;  /* Hash table: nodo -> hash table di adiacenza */
    int (*compare)(const void*, const void*);        /* Funzione di confronto nodi */
    unsigned long (*hash)(const void*);              /* Funzione hash nodi */
};

/**
 * @brief Crea un nuovo grafo vuoto.
 */
Graph graph_create(int labelled, int directed,
                   int (*compare)(const void*, const void*),
                   unsigned long (*hash)(const void*)) {
    if (!compare || !hash) return NULL;

    Graph gr = (Graph)malloc(sizeof(struct graph));
    if (!gr) return NULL;

    gr->directed = directed;
    gr->labelled = labelled;
    gr->num_nodes = 0;
    gr->num_edges = 0;
    gr->compare = compare;
    gr->hash = hash;

    gr->nodes = hash_table_create(compare, hash);
    if (!gr->nodes) {
        free(gr);
        return NULL;
    }

    return gr;
}

/**
 * @brief Verifica se il grafo è diretto.
 */
int graph_is_directed(const Graph gr) {
    return gr ? gr->directed : 0;
}

/**
 * @brief Verifica se il grafo è etichettato.
 */
int graph_is_labelled(const Graph gr) {
    return gr ? gr->labelled : 0;
}

/**
 * @brief Aggiunge un nodo al grafo.
 */
int graph_add_node(Graph gr, const void *node) {
    if (!gr || !node) return 0;

    /* Verifica se il nodo esiste già */
    if (hash_table_contains_key(gr->nodes, node))
        return 0;

    /* Crea hash table di adiacenza per il nuovo nodo */
    HashTable *adj_list = hash_table_create(gr->compare, gr->hash);
    if (!adj_list) return 0;

    /* Aggiunge il nodo alla hash table principale */
    hash_table_put(gr->nodes, (void *)node, adj_list);
    gr->num_nodes++;

    return 1;
}

/**
 * @brief Verifica se un nodo esiste nel grafo.
 */
int graph_contains_node(const Graph gr, const void *node) {
    if (!gr || !node) return 0;
    return hash_table_contains_key(gr->nodes, node);
}

/**
 * @brief Rimuove un nodo dal grafo e tutti gli archi incidenti.
 */
int graph_remove_node(Graph gr, const void *node) {
    if (!gr || !node) return 0;

    /* Verifica che il nodo esista */
    if (!hash_table_contains_key(gr->nodes, node))
        return 0;

    /* Ottieni la lista di adiacenza del nodo da rimuovere */
    HashTable *adj_list = (HashTable *)hash_table_get(gr->nodes, node);
    if (!adj_list) return 0;

    /* Conta e rimuovi gli archi uscenti */
    int out_edges = hash_table_size(adj_list);

    /* Libera la lista di adiacenza */
    hash_table_free(adj_list);

    /* Rimuovi tutti gli archi entranti verso questo nodo */
    void **all_nodes = hash_table_keyset(gr->nodes);
    int total_nodes = hash_table_size(gr->nodes);

    if (all_nodes) {
        for (int i = 0; i < total_nodes; i++) {
            /* Salta il nodo stesso */
            if (gr->compare(all_nodes[i], node) == 0)
                continue;

            /* Ottieni la lista di adiacenza dell'altro nodo */
            HashTable *other_adj = (HashTable *)hash_table_get(gr->nodes, all_nodes[i]);
            if (other_adj && hash_table_contains_key(other_adj, node)) {
                hash_table_remove(other_adj, node);

                /* Per grafi diretti, decrementa il contatore archi */
                if (gr->directed) {
                    gr->num_edges--;
                }
            }
        }
        free(all_nodes);
    }

    /* Per grafi non diretti, gli archi sono già stati contati una volta */
    /* Per grafi diretti, aggiorna il contatore con gli archi uscenti */
    if (gr->directed) {
        gr->num_edges -= out_edges;
    } else {
        /* Per non diretti, ogni arco uscente è anche entrante */
        gr->num_edges -= out_edges;
    }

    /* Rimuovi il nodo dalla hash table principale */
    hash_table_remove(gr->nodes, node);
    gr->num_nodes--;

    return 1;
}

/**
 * @brief Aggiunge un arco tra due nodi.
 */
int graph_add_edge(Graph gr, const void *node1, const void *node2, const void *label) {
    if (!gr || !node1 || !node2) return 0;

    /* Verifica vincoli sulle etichette */
    if (gr->labelled && !label) return 0;
    if (!gr->labelled && label) label = NULL;

    /* Verifica che entrambi i nodi esistano */
    if (!hash_table_contains_key(gr->nodes, node1) ||
        !hash_table_contains_key(gr->nodes, node2))
        return 0;

    /* Ottieni la lista di adiacenza del nodo sorgente */
    HashTable *adj_list = (HashTable *)hash_table_get(gr->nodes, node1);
    if (!adj_list) return 0;

    /* Verifica se l'arco esiste già */
    if (hash_table_contains_key(adj_list, node2))
        return 0;

    /* Aggiungi l'arco node1 -> node2 */
    hash_table_put(adj_list, (void *)node2, (void *)label);

    /* Se il grafo è non diretto, aggiungi anche node2 -> node1 */
    if (!gr->directed) {
        HashTable *adj_list_reverse = (HashTable *)hash_table_get(gr->nodes, node2);
        if (adj_list_reverse) {
            hash_table_put(adj_list_reverse, (void *)node1, (void *)label);
        }
    }

    /* Incrementa il contatore archi (una sola volta anche per grafi non diretti) */
    gr->num_edges++;

    return 1;
}

/**
 * @brief Verifica se un arco esiste tra due nodi.
 */
int graph_contains_edge(const Graph gr, const void *node1, const void *node2) {
    if (!gr || !node1 || !node2) return 0;

    /* Verifica che il nodo sorgente esista */
    if (!hash_table_contains_key(gr->nodes, node1))
        return 0;

    /* Ottieni la lista di adiacenza */
    HashTable *adj_list = (HashTable *)hash_table_get(gr->nodes, node1);
    if (!adj_list) return 0;

    /* Verifica se node2 è nella lista di adiacenza di node1 */
    return hash_table_contains_key(adj_list, node2);
}

/**
 * @brief Rimuove un arco tra due nodi.
 */
int graph_remove_edge(Graph gr, const void *node1, const void *node2) {
    if (!gr || !node1 || !node2) return 0;

    /* Verifica che entrambi i nodi esistano */
    if (!hash_table_contains_key(gr->nodes, node1) ||
        !hash_table_contains_key(gr->nodes, node2))
        return 0;

    /* Ottieni la lista di adiacenza del nodo sorgente */
    HashTable *adj_list = (HashTable *)hash_table_get(gr->nodes, node1);
    if (!adj_list) return 0;

    /* Verifica se l'arco esiste */
    if (!hash_table_contains_key(adj_list, node2))
        return 0;

    /* Rimuovi l'arco node1 -> node2 */
    hash_table_remove(adj_list, node2);

    /* Se il grafo è non diretto, rimuovi anche node2 -> node1 */
    if (!gr->directed) {
        HashTable *adj_list_reverse = (HashTable *)hash_table_get(gr->nodes, node2);
        if (adj_list_reverse) {
            hash_table_remove(adj_list_reverse, node1);
        }
    }

    /* Decrementa il contatore archi */
    gr->num_edges--;

    return 1;
}

/**
 * @brief Restituisce l'etichetta di un arco.
 */
void *graph_get_label(const Graph gr, const void *node1, const void *node2) {
    if (!gr || !node1 || !node2) return NULL;

    /* Se il grafo non è etichettato, restituisce sempre NULL */
    if (!gr->labelled) return NULL;

    /* Verifica che il nodo sorgente esista */
    if (!hash_table_contains_key(gr->nodes, node1))
        return NULL;

    /* Ottieni la lista di adiacenza */
    HashTable *adj_list = (HashTable *)hash_table_get(gr->nodes, node1);
    if (!adj_list) return NULL;

    /* Verifica che l'arco esista */
    if (!hash_table_contains_key(adj_list, node2))
        return NULL;

    /* Restituisci l'etichetta */
    return hash_table_get(adj_list, node2);
}

/**
 * @brief Restituisce il numero di archi nel grafo.
 */
int graph_num_edges(const Graph gr) {
    if (!gr) return 0;
    return gr->num_edges;
}

/**
 * @brief Restituisce tutti gli archi del grafo.
 * NOTA: Restituisce Edge** (array di puntatori a Edge)
 */
Edge **graph_get_edges(const Graph gr) {
    if (!gr) return NULL;

    /* Alloca array di puntatori a Edge */
    Edge **edges = (Edge **)malloc(gr->num_edges * sizeof(Edge *));
    if (!edges) return NULL;

    int edge_idx = 0;

    /* Ottieni tutti i nodi */
    void **nodes = hash_table_keyset(gr->nodes);
    if (!nodes) {
        free(edges);
        return NULL;
    }
    int num_nodes = hash_table_size(gr->nodes);

    /* Itera tutti i nodi */
    for (int i = 0; i < num_nodes; i++) {
        void *source = nodes[i];

        /* Ottieni la lista di adiacenza */
        HashTable *adj_list = (HashTable *)hash_table_get(gr->nodes, source);
        if (!adj_list) continue;

        /* Ottieni tutti i vicini */
        void **neighbors = hash_table_keyset(adj_list);
        int num_neighbors = hash_table_size(adj_list);

        if (neighbors) {
            for (int j = 0; j < num_neighbors; j++) {
                void *dest = neighbors[j];

                /* Per grafi non diretti, evita duplicati */
                if (!gr->directed) {
                    /* Aggiungi solo se source <= dest (usando compare) */
                    if (gr->compare(source, dest) > 0) {
                        continue;
                    }
                }

                /* Alloca singolo Edge */
                edges[edge_idx] = (Edge *)malloc(sizeof(Edge));
                if (edges[edge_idx]) {
                    edges[edge_idx]->source = source;
                    edges[edge_idx]->dest = dest;
                    edges[edge_idx]->label = hash_table_get(adj_list, dest);
                    edge_idx++;
                }
            }
            free(neighbors);
        }
    }

    free(nodes);

    return edges;
}

/**
 * @brief Restituisce i nodi adiacenti a un dato nodo.
 */
void **graph_get_neighbours(const Graph gr, const void *node) {
    if (!gr || !node) return NULL;

    /* Verifica che il nodo esista */
    if (!hash_table_contains_key(gr->nodes, node))
        return NULL;

    /* Ottieni la lista di adiacenza */
    HashTable *adj_list = (HashTable *)hash_table_get(gr->nodes, node);
    if (!adj_list) return NULL;

    /* Restituisci tutte le chiavi (i vicini) */
    return hash_table_keyset(adj_list);
}

/**
 * @brief Restituisce il numero di nodi adiacenti.
 */
int graph_num_neighbours(const Graph gr, const void *node) {
    if (!gr || !node) return 0;

    /* Verifica che il nodo esista */
    if (!hash_table_contains_key(gr->nodes, node))
        return 0;

    /* Ottieni la lista di adiacenza */
    HashTable *adj_list = (HashTable *)hash_table_get(gr->nodes, node);
    if (!adj_list) return 0;

    /* Restituisci la dimensione */
    return hash_table_size(adj_list);
}

/**
 * @brief Restituisce il numero di nodi nel grafo.
 */
int graph_num_nodes(const Graph gr) {
    if (!gr) return 0;
    return gr->num_nodes;
}

/**
 * @brief Restituisce tutti i nodi del grafo.
 */
void **graph_get_nodes(const Graph gr) {
    if (!gr) return NULL;
    return hash_table_keyset(gr->nodes);
}

/**
 * @brief Libera tutta la memoria allocata per il grafo.
 */
void graph_free(Graph gr) {
    if (!gr) return;

    /* Ottieni tutti i nodi */
    void **nodes = hash_table_keyset(gr->nodes);
    int num_nodes = hash_table_size(gr->nodes);

    /* Libera tutte le liste di adiacenza */
    if (nodes) {
        for (int i = 0; i < num_nodes; i++) {
            HashTable *adj_list = (HashTable *)hash_table_get(gr->nodes, nodes[i]);
            if (adj_list) {
                hash_table_free(adj_list);
            }
        }
        free(nodes);
    }

    /* Libera la hash table principale */
    hash_table_free(gr->nodes);

    /* Libera la struttura grafo */
    free(gr);
}