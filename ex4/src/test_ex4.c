#include "graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Unity setup hook.
 */
void setUp(void) {}

/**
 * @brief Unity teardown hook.
 */
void tearDown(void) {}

/* --- TEST UTILITIES --- */

#define FAIL(msg) do { fprintf(stderr, "Test failed: %s (line %d)\n", msg, __LINE__); return 0; } while(0)
#define CHECK(cond, msg) do { if(!(cond)) FAIL(msg); } while(0)

/* Helper functions for string keys */

/**
 * @brief Compare two strings.
 * @param a First string.
 * @param b Second string.
 * @return Result of strcmp.
 */
int cmpstr(const void *a, const void *b) {
    return strcmp((const char *)a, (const char *)b);
}

/**
 * @brief Hash a string using djb2.
 * @param a String pointer.
 * @return Hash value.
 */
unsigned long hashstr(const void *a) {
    const char *str = (const char *)a;
    unsigned long hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
    return hash;
}

/* --- TESTS --- */

/**
 * TEST 1: DIRECTED GRAPH
 * @brief Test directed graph edge behavior.
 * @return 1 on success, 0 on failure.
 */
int test_directed() {
    /* Create directed, labelled graph */
    Graph *g = graph_create(1, 1, cmpstr, hashstr);
    
    graph_add_node(g, "A");
    graph_add_node(g, "B");
    
    /* Add only A -> B */
    graph_add_edge(g, "A", "B", "label");
    
    /* Checks */
    CHECK(graph_contains_edge(g, "A", "B") == 1, "Edge A->B must exist");
    
    /* In a directed graph, B->A must not exist automatically */
    CHECK(graph_contains_edge(g, "B", "A") == 0, "Edge B->A must not exist in a directed graph");
    
    graph_free(g);
    return 1;
}

/**
 * TEST 2: UNDIRECTED GRAPH
 * @brief Test undirected graph edge behavior.
 * @return 1 on success, 0 on failure.
 */
int test_undirected() {
    /* Create undirected, labelled graph */
    Graph *g = graph_create(1, 0, cmpstr, hashstr);
    
    graph_add_node(g, "X");
    graph_add_node(g, "Y");
    
    /* Add connection X - Y */
    graph_add_edge(g, "X", "Y", "strada");
    
    /* Checks */
    CHECK(graph_contains_edge(g, "X", "Y") == 1, "Edge X-Y must exist");
    
    /* In an undirected graph, the reverse edge must exist or be implicit */
    CHECK(graph_contains_edge(g, "Y", "X") == 1, "Edge Y-X must exist automatically");
    
    graph_free(g);
    return 1;
}

/**
 * TEST 3: LABELS (Weighted/Labeled)
 * @brief Test label storage and retrieval.
 * @return 1 on success, 0 on failure.
 */
int test_labels() {
    /* Create directed, labelled graph */
    Graph *g = graph_create(1, 1, cmpstr, hashstr);
    
    graph_add_node(g, "Roma");
    graph_add_node(g, "Napoli");
    
    /* Add edge with a specific label */
    char *dist = "200km";
    graph_add_edge(g, "Roma", "Napoli", dist);
    
    /* Fetch label */
    void *label = graph_get_label(g, "Roma", "Napoli");
    CHECK(label != NULL, "Label must not be NULL");
    CHECK(strcmp((char *)label, "200km") == 0, "Label must match '200km'");
    
    graph_free(g);
    return 1;
}

/**
 * TEST 4: EDGE CASES (Unlabeled + Self-loops)
 * @brief Test self-loops and null label handling.
 * @return 1 on success, 0 on failure.
 */
int test_edge_cases() {
    /* Create directed, UNLABELLED graph */
    Graph *g = graph_create(0, 1, cmpstr, hashstr);
    
    graph_add_node(g, "Me");
    
    /* 1. NULL label (unlabelled graph) */
    /* The library must accept NULL when the graph is unlabelled */
    graph_add_edge(g, "Me", "Me", NULL);
    CHECK(graph_contains_edge(g, "Me", "Me") == 1, "Self-loops must be supported");
    
    void *label = graph_get_label(g, "Me", "Me");
    CHECK(label == NULL, "Label must be NULL in an unlabelled graph");
    
    graph_free(g);
    return 1;
}

/**
 * TEST 5: NULL LABELS UNLABELLED (Extra)
 * @brief Test label constraints for labelled/unlabelled graphs.
 * @return 1 on success, 0 on failure.
 */
int test_null_labels_check() {
    /* Case A: labelled graph - NULL label forbidden */
    Graph *g_lab = graph_create(1, 1, cmpstr, hashstr);
    graph_add_node(g_lab, "A");
    graph_add_node(g_lab, "B");
    
    /* In a labelled graph, inserting a NULL label should fail (return 0) */
    int res = graph_add_edge(g_lab, "A", "B", NULL);
    CHECK(res == 0, "Inserting NULL label in a labelled graph must fail");
    CHECK(graph_contains_edge(g_lab, "A", "B") == 0, "The edge must not be added");
    
    graph_free(g_lab);
    
    /* Case B: unlabelled graph - non-NULL label ignored or stored as NULL */
    Graph *g_unlab = graph_create(0, 1, cmpstr, hashstr);
    graph_add_node(g_unlab, "X");
    graph_add_node(g_unlab, "Y");
    
    /* Pass a fake label string, should be forced to NULL */
    graph_add_edge(g_unlab, "X", "Y", "Something");
    CHECK(graph_contains_edge(g_unlab, "X", "Y") == 1, "The edge must be added");
    
    void *lbl = graph_get_label(g_unlab, "X", "Y");
    CHECK(lbl == NULL, "Label must be NULL for unlabelled graphs even if a non-null value is provided");
    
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
 * TEST 7: NEIGHBOURS + COUNTS
 * @brief Test neighbour retrieval and counts.
 * @return 1 on success, 0 on failure.
 */
int test_neighbours() {
    Graph *g = graph_create(1, 0, cmpstr, hashstr); /* Undirected */
    
    graph_add_node(g, "N1");
    graph_add_node(g, "N2");
    graph_add_node(g, "N3");
    
    graph_add_edge(g, "N1", "N2", "L");
    graph_add_edge(g, "N1", "N3", "L");
    
    CHECK(graph_num_nodes(g) == 3, "Node count is correct");
    
    /* Undirected: N1-N2, N1-N3 => Edge count? 
       Usually undirected edges count as 1 per pair, but implementation uses 
       directed edges (2)? Let's check graph_num_edges() implementation or assumptions.
       
       The requirement says: "For undirected graphs, this counts the unique connections."
       My implementation increments num_edges once per add_edge() call even if undirected
       (it adds two entries but increments once). */
    CHECK(graph_num_edges(g) == 2, "Edge count (unique connections) is correct");
    
    /* Neighbours of N1: {N2, N3} */
    int deg = graph_num_neighbours(g, "N1");
    CHECK(deg == 2, "Degree of N1 is correct");
    
    void **neighs = graph_get_neighbours(g, "N1");
    CHECK(neighs != NULL, "Neighbours list must not be NULL");
    
    /* Verify content (order not guaranteed) */
    int found2 = 0, found3 = 0;
    for (int i = 0; i < deg; i++) {
        if (strcmp((char *)neighs[i], "N2") == 0) found2 = 1;
        if (strcmp((char *)neighs[i], "N3") == 0) found3 = 1;
    }
    free(neighs); /* Caller must free */
    
    CHECK(found2 && found3, "All expected neighbours found");
    
    /* Neighbours of N2: {N1} (undirected) */
    CHECK(graph_num_neighbours(g, "N2") == 1, "Degree of N2 is correct (undirected)");
    
    graph_free(g);
    return 1;
}

/**
 * TEST 8: ADD NODE
 * @brief Test node addition and duplicate prevention.
 * @return 1 on success, 0 on failure.
 */
int test_add_node() {
    Graph *g = graph_create(0, 1, cmpstr, hashstr);
    
    // Add first node
    CHECK(graph_add_node(g, "A") == 1, "First node addition must succeed");
    CHECK(graph_contains_node(g, "A") == 1, "Node A must exist");
    CHECK(graph_num_nodes(g) == 1, "Node count must be 1");
    
    // Try to add duplicate
    CHECK(graph_add_node(g, "A") == 0, "Duplicate node addition must fail");
    CHECK(graph_num_nodes(g) == 1, "Node count must still be 1");
    
    // Add another node
    CHECK(graph_add_node(g, "B") == 1, "Second node addition must succeed");
    CHECK(graph_num_nodes(g) == 2, "Node count must be 2");
    
    graph_free(g);
    return 1;
}


/**
 * @brief Run the graph test suite.
 * @return 0 on success, non-zero on failure.
 */
int main() {
    if (!test_directed()) return -1;
    if (!test_undirected()) return -1;
    if (!test_labels()) return -1;
    if (!test_edge_cases()) return -1;
    if (!test_null_labels_check()) return -1;
    if (!test_removal()) return -1;
    if (!test_neighbours()) return -1;
    
    printf("All tests passed!\n");
    return 0;
}
