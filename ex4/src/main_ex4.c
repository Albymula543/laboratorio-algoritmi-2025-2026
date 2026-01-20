#include "graph.h"
#include "bfs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Confronta due stringhe (città).
 */
int compare_cities(const void *a, const void *b) {
    return strcmp((const char *)a, (const char *)b);
}

/**
 * @brief Calcola l'hash di una stringa usando djb2.
 */
unsigned long hash_city(const void *a) {
    const char *str = (const char *)a;
    unsigned long hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c;
    return hash;
}

/**
 * @brief Duplica una stringa allocando nuova memoria.
 * @param str Stringa da duplicare.
 * @return Puntatore alla stringa duplicata.
 */
char *strdup_custom(const char *str) {
    size_t len = strlen(str) + 1;
    char *dup = (char *)malloc(len);
    if (dup) memcpy(dup, str, len);
    return dup;
}

/**
 * @brief Carica il grafo dal file CSV italian_dist_graph.csv.
 * @param filename Nome del file CSV.
 * @return Puntatore al grafo caricato, NULL in caso di errore.
 */
Graph *load_graph_from_csv(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Errore: impossibile aprire il file %s\n", filename);
        return NULL;
    }
    
    /* Crea grafo non diretto ed etichettato (distanze) */
    Graph *graph = graph_create(1, 0, compare_cities, hash_city);
    if (!graph) {
        fclose(file);
        return NULL;
    }
    
    char line[1024];
    int line_num = 0;
    
    while (fgets(line, sizeof(line), file)) {
        line_num++;
        
        /* Rimuovi newline */
        line[strcspn(line, "\r\n")] = '\0';
        
        /* Parsing: place1,place2,distance */
        char place1[256], place2[256];
        float distance;
        
        /* Trova le virgole */
        char *comma1 = strchr(line, ',');
        if (!comma1) continue;
        
        char *comma2 = strchr(comma1 + 1, ',');
        if (!comma2) continue;
        
        /* Estrai place1 */
        size_t len1 = comma1 - line;
        if (len1 >= sizeof(place1)) continue;
        strncpy(place1, line, len1);
        place1[len1] = '\0';
        
        /* Estrai place2 */
        size_t len2 = comma2 - (comma1 + 1);
        if (len2 >= sizeof(place2)) continue;
        strncpy(place2, comma1 + 1, len2);
        place2[len2] = '\0';
        
        /* Estrai distance */
        distance = atof(comma2 + 1);
        
        /* Aggiungi nodi (se non esistono) */
        if (!graph_contains_node(graph, place1)) {
            char *city1 = strdup_custom(place1);
            graph_add_node(graph, city1);
        }
        
        if (!graph_contains_node(graph, place2)) {
            char *city2 = strdup_custom(place2);
            graph_add_node(graph, city2);
        }
        
        /* Aggiungi arco (non diretto, quindi solo una volta) */
        /* L'etichetta è la distanza (convertiamo in stringa per semplicità) */
        char *dist_label = (char *)malloc(32);
        snprintf(dist_label, 32, "%.2f", distance);
        
        graph_add_edge(graph, place1, place2, dist_label);
    }
    
    fclose(file);
    printf("Grafo caricato: %d nodi, %d archi\n", 
           graph_num_nodes(graph), graph_num_edges(graph));
    
    return graph;
}

/**
 * @brief Salva l'ordine di visita BFS su file.
 * @param filename Nome del file di output.
 * @param visit_order Array dei nodi visitati (terminato da NULL).
 * @return 0 in caso di successo, -1 in caso di errore.
 */
int save_visit_order(const char *filename, void **visit_order) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        fprintf(stderr, "Errore: impossibile creare il file %s\n", filename);
        return -1;
    }
    
    int count = 0;
    for (int i = 0; visit_order[i] != NULL; i++) {
        fprintf(file, "%s\n", (char *)visit_order[i]);
        count++;
    }
    
    fclose(file);
    printf("Visita BFS completata: %d località visitate\n", count);
    printf("Risultati salvati in: %s\n", filename);
    
    return 0;
}

/**
 * @brief Programma principale per l'esercizio 4.
 */
int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Uso: %s <input_csv> <città_partenza> <output_file>\n", argv[0]);
        fprintf(stderr, "Esempio: %s italian_dist_graph.csv Torino output.txt\n", argv[0]);
        return 1;
    }
    
    const char *csv_file = argv[1];
    const char *start_city = argv[2];
    const char *output_file = argv[3];
    
    printf("=== Esercizio 4: Grafo e BFS ===\n");
    printf("File CSV: %s\n", csv_file);
    printf("Città di partenza: %s\n", start_city);
    printf("File di output: %s\n\n", output_file);
    
    /* Carica il grafo dal CSV */
    Graph *graph = load_graph_from_csv(csv_file);
    if (!graph) {
        return 1;
    }
    
    /* Verifica che la città di partenza esista */
    if (!graph_contains_node(graph, start_city)) {
        fprintf(stderr, "Errore: la città '%s' non è presente nel grafo\n", start_city);
        graph_free(graph);
        return 1;
    }
    
    /* Esegui la visita BFS */
    printf("Esecuzione BFS da '%s'...\n", start_city);
    void **visit_order = breadth_first_visit(graph, (void *)start_city, 
                                             compare_cities, hash_city);
    
    if (!visit_order) {
        fprintf(stderr, "Errore durante la visita BFS\n");
        graph_free(graph);
        return 1;
    }
    
    /* Salva i risultati */
    if (save_visit_order(output_file, visit_order) != 0) {
        free(visit_order);
        graph_free(graph);
        return 1;
    }
    
    /* Libera la memoria */
    free(visit_order);
    graph_free(graph);
    
    printf("\nEsecuzione completata con successo!\n");
    return 0;
}
