#include "graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Hook di setup per Unity.
 */
void setUp(void) {}

/**
 * @brief Hook di teardown per Unity.
 */
void tearDown(void) {}

/* --- UTILITÀ PER I TEST --- */

#define FAIL(msg) do { fprintf(stderr, "Test fallito: %s (riga %d)\n", msg, __LINE__); return 0; } while(0)
#define CHECK(cond, msg) do { if(!(cond)) FAIL(msg); } while(0)

/* Funzioni helper per chiavi stringa */

/**
 * @brief Confronta due stringhe.
 * @param a Prima stringa.
 * @param b Seconda stringa.
 * @return Risultato di strcmp.
 */
int cmpstr(const void *a, const void *b) {
    return strcmp((const char *)a, (const char *)b);
}

/**
 * @brief Calcola l'hash di una stringa usando djb2.
 * @param a Puntatore alla stringa.
 * @return Valore hash.
 */
unsigned long hashstr(const void *a) {
    const char *str = (const char *)a;
    unsigned long hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
    return hash;
}

/* --- TEST --- */

/**
 * TEST 1: GRAFO DIRETTO
 * @brief Testa il comportamento degli archi in un grafo diretto.
 * @return 1 in caso di successo, 0 in caso di fallimento.
 */
int test_directed() {
    /* Crea un grafo diretto ed etichettato */
    Graph *g = graph_create(1, 1, cmpstr, hashstr);
    
    graph_add_node(g, "A");
    graph_add_node(g, "B");
    
    /* Aggiungi solo A -> B */
    graph_add_edge(g, "A", "B", "etichetta");
    
    /* Verifiche */
    CHECK(graph_contains_edge(g, "A", "B") == 1, "L'arco A->B deve esistere");
    
    /* In un grafo diretto, B->A non deve esistere automaticamente */
    CHECK(graph_contains_edge(g, "B", "A") == 0, "L'arco B->A non deve esistere in un grafo diretto");
    
    graph_free(g);
    return 1;
}

/**
 * TEST 2: GRAFO NON DIRETTO
 * @brief Testa il comportamento degli archi in un grafo non diretto.
 * @return 1 in caso di successo, 0 in caso di fallimento.
 */
int test_undirected() {
    /* Crea un grafo non diretto ed etichettato */
    Graph *g = graph_create(1, 0, cmpstr, hashstr);
    
    graph_add_node(g, "X");
    graph_add_node(g, "Y");
    
    /* Aggiungi connessione X - Y */
    graph_add_edge(g, "X", "Y", "strada");
    
    /* Verifiche */
    CHECK(graph_contains_edge(g, "X", "Y") == 1, "L'arco X-Y deve esistere");
    
    /* In un grafo non diretto, l'arco inverso deve esistere o essere implicito */
    CHECK(graph_contains_edge(g, "Y", "X") == 1, "L'arco Y-X deve esistere automaticamente");
    
    graph_free(g);
    return 1;
}

/**
 * TEST 3: ETICHETTE (Pesato/Etichettato)
 * @brief Testa la memorizzazione e il recupero delle etichette.
 * @return 1 in caso di successo, 0 in caso di fallimento.
 */
int test_labels() {
    /* Crea un grafo diretto ed etichettato */
    Graph *g = graph_create(1, 1, cmpstr, hashstr);
    
    graph_add_node(g, "Roma");
    graph_add_node(g, "Napoli");
    
    /* Aggiungi arco con un'etichetta specifica */
    char *dist = "200km";
    graph_add_edge(g, "Roma", "Napoli", dist);
    
    /* Recupera l'etichetta */
    void *label = graph_get_label(g, "Roma", "Napoli");
    CHECK(label != NULL, "L'etichetta non deve essere NULL");
    CHECK(strcmp((char *)label, "200km") == 0, "L'etichetta deve corrispondere a '200km'");
    
    graph_free(g);
    return 1;
}

/**
 * TEST 4: CASI LIMITE (Non etichettato + Self-loop)
 * @brief Testa i self-loop e la gestione delle etichette NULL.
 * @return 1 in caso di successo, 0 in caso di fallimento.
 */
int test_edge_cases() {
    /* Crea un grafo diretto e NON etichettato */
    Graph *g = graph_create(0, 1, cmpstr, hashstr);
    
    graph_add_node(g, "Me");
    
    /* 1. Etichetta NULL (grafo non etichettato) */
    /* La libreria deve accettare NULL quando il grafo non è etichettato */
    graph_add_edge(g, "Me", "Me", NULL);
    CHECK(graph_contains_edge(g, "Me", "Me") == 1, "I self-loop devono essere supportati");
    
    void *label = graph_get_label(g, "Me", "Me");
    CHECK(label == NULL, "L'etichetta deve essere NULL in un grafo non etichettato");
    
    graph_free(g);
    return 1;
}

/**
 * TEST 5: ETICHETTE NULL E NON ETICHETTATI (Extra)
 * @brief Testa i vincoli sulle etichette per grafi etichettati/non etichettati.
 * @return 1 in caso di successo, 0 in caso di fallimento.
 */
int test_null_labels_check() {
    /* Caso A: grafo etichettato - etichetta NULL vietata */
    Graph *g_lab = graph_create(1, 1, cmpstr, hashstr);
    graph_add_node(g_lab, "A");
    graph_add_node(g_lab, "B");
    
    /* In un grafo etichettato, inserire un'etichetta NULL deve fallire (return 0) */
    int res = graph_add_edge(g_lab, "A", "B", NULL);
    CHECK(res == 0, "Inserire un'etichetta NULL in un grafo etichettato deve fallire");
    CHECK(graph_contains_edge(g_lab, "A", "B") == 0, "L'arco non deve essere aggiunto");
    
    graph_free(g_lab);
    
    /* Caso B: grafo non etichettato - etichetta non-NULL ignorata o memorizzata come NULL */
    Graph *g_unlab = graph_create(0, 1, cmpstr, hashstr);
    graph_add_node(g_unlab, "X");
    graph_add_node(g_unlab, "Y");
    
    /* Passa una stringa fittizia come etichetta, deve essere forzata a NULL */
    graph_add_edge(g_unlab, "X", "Y", "Qualcosa");
    CHECK(graph_contains_edge(g_unlab, "X", "Y") == 1, "L'arco deve essere aggiunto");
    
    void *lbl = graph_get_label(g_unlab, "X", "Y");
    CHECK(lbl == NULL, "L'etichetta deve essere NULL per grafi non etichettati anche se viene fornito un valore non-null");
    
    graph_free(g_unlab);
    return 1;
}

/**
 * TEST 6: RIMOZIONE (Nodi + Archi)
 * @brief Testa la rimozione di nodi e archi.
 * @return 1 in caso di successo, 0 in caso di fallimento.
 */
int test_removal() {
    Graph *g = graph_create(1, 1, cmpstr, hashstr);
    
    graph_add_node(g, "A");
    graph_add_node(g, "B");
    graph_add_node(g, "C");
    
    graph_add_edge(g, "A", "B", "L1");
    graph_add_edge(g, "A", "C", "L2");
    graph_add_edge(g, "B", "C", "L3");
    
    /* 1. Rimuovi arco */
    CHECK(graph_num_edges(g) == 3, "Devono esserci 3 archi");
    CHECK(graph_remove_edge(g, "A", "C") == 1, "La rimozione di A->C deve avere successo");
    CHECK(graph_contains_edge(g, "A", "C") == 0, "A->C non deve più esistere");
    CHECK(graph_num_edges(g) == 2, "Il conteggio degli archi dopo la rimozione è errato");
    
    /* 2. Rimuovi nodo */
    CHECK(graph_remove_node(g, "B") == 1, "La rimozione del nodo B deve avere successo");
    CHECK(graph_contains_node(g, "B") == 0, "Il nodo B non deve esistere");
    
    /* Verifica la rimozione degli archi connessi */
    /* A->B deve essere rimosso (uscente da A) */
    CHECK(graph_contains_edge(g, "A", "B") == 0, "L'arco A->B deve essere rimosso con B");
    
    /* B->C deve essere rimosso (uscente da B)
       Non possiamo verificare graph_contains_edge(B, C) direttamente perché B non esiste più.
       Verifichiamo invece il conteggio degli archi. */
    CHECK(graph_num_edges(g) == 0, "Tutti gli archi incidenti su B devono essere rimossi");
    
    graph_free(g);
    return 1;
}

/**
 * TEST 7: VICINI + CONTEGGI
 * @brief Testa il recupero dei vicini e i conteggi.
 * @return 1 in caso di successo, 0 in caso di fallimento.
 */
int test_neighbours() {
    Graph *g = graph_create(1, 0, cmpstr, hashstr); /* Non diretto */
    
    graph_add_node(g, "N1");
    graph_add_node(g, "N2");
    graph_add_node(g, "N3");
    
    graph_add_edge(g, "N1", "N2", "L");
    graph_add_edge(g, "N1", "N3", "L");
    
    CHECK(graph_num_nodes(g) == 3, "Il conteggio dei nodi è corretto");
    
    /* Non diretto: N1-N2, N1-N3 => Conteggio archi?
       Solitamente gli archi non diretti contano come 1 per coppia, ma l'implementazione usa
       archi diretti (2)? Verifichiamo l'implementazione di graph_num_edges() o le assunzioni.
       Il requisito dice: "Per grafi non diretti, questo conta le connessioni uniche."
       La mia implementazione incrementa num_edges una volta per chiamata add_edge() anche se non diretto
       (aggiunge due entry ma incrementa una volta sola). */
    CHECK(graph_num_edges(g) == 2, "Il conteggio degli archi (connessioni uniche) è corretto");
    
    /* Vicini di N1: {N2, N3} */
    int deg = graph_num_neighbours(g, "N1");
    CHECK(deg == 2, "Il grado di N1 è corretto");
    
    void **neighs = graph_get_neighbours(g, "N1");
    CHECK(neighs != NULL, "La lista dei vicini non deve essere NULL");
    
    /* Verifica il contenuto (l'ordine non è garantito) */
    int found2 = 0, found3 = 0;
    for (int i = 0; i < deg; i++) {
        if (strcmp((char *)neighs[i], "N2") == 0) found2 = 1;
        if (strcmp((char *)neighs[i], "N3") == 0) found3 = 1;
    }
    free(neighs); /* Il chiamante deve liberare la memoria */
    
    CHECK(found2 && found3, "Tutti i vicini attesi devono essere trovati");
    
    /* Vicini di N2: {N1} (non diretto) */
    CHECK(graph_num_neighbours(g, "N2") == 1, "Il grado di N2 è corretto (non diretto)");
    
    graph_free(g);
    return 1;
}

/**
 * TEST 8: AGGIUNTA NODO
 * @brief Testa l'aggiunta di nodi e la prevenzione di duplicati.
 * @return 1 in caso di successo, 0 in caso di fallimento.
 */
int test_add_node() {
    Graph *g = graph_create(0, 1, cmpstr, hashstr);
    
    /* Aggiungi primo nodo */
    CHECK(graph_add_node(g, "A") == 1, "La prima aggiunta di nodo deve avere successo");
    CHECK(graph_contains_node(g, "A") == 1, "Il nodo A deve esistere");
    CHECK(graph_num_nodes(g) == 1, "Il conteggio dei nodi deve essere 1");
    
    /* Prova ad aggiungere duplicato */
    CHECK(graph_add_node(g, "A") == 0, "L'aggiunta di nodo duplicato deve fallire");
    CHECK(graph_num_nodes(g) == 1, "Il conteggio dei nodi deve rimanere 1");
    
    /* Aggiungi un altro nodo */
    CHECK(graph_add_node(g, "B") == 1, "La seconda aggiunta di nodo deve avere successo");
    CHECK(graph_num_nodes(g) == 2, "Il conteggio dei nodi deve essere 2");
    
    graph_free(g);
    return 1;
}

/**
 * @brief Esegue la suite di test per il grafo.
 * @return 0 in caso di successo, non-zero in caso di fallimento.
 */
int main() {
    if (!test_directed()) return -1;
    if (!test_undirected()) return -1;
    if (!test_labels()) return -1;
    if (!test_edge_cases()) return -1;
    if (!test_null_labels_check()) return -1;
    if (!test_removal()) return -1;
    if (!test_neighbours()) return -1;
    if (!test_add_node()) return -1;  
    
    printf("Tutti i test sono passati!\n");
    return 0;
}
