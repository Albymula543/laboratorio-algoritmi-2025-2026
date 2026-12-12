#include "bfs.h"
#include "graph.h"
#include <hash_table.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/stat.h>

/**
 * @brief Compares two C strings.
 *
 * @param a Pointer to the first string.
 * @param b Pointer to the second string.
 * @return strcmp-style comparison result.
 */
static int compare_str(const void *a, const void *b) {
    return strcmp((const char *)a, (const char *)b);
}

/**
 * @brief Computes a djb2 hash for a C string.
 *
 * @param a Pointer to the string.
 * @return Hash value.
 */
static unsigned long hash_str(const void *a) {
    const char *str = (const char *)a;
    unsigned long hash = 5381;
    int c;
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + (unsigned long)c;
    }
    return hash;
}

/**
 * @brief Frees edge labels allocated for a labelled graph.
 *
 * @param gr Graph instance.
 */
static void free_graph_labels(Graph gr) {
    if (!gr || !graph_is_labelled(gr))
        return;

    int edge_count = graph_num_edges(gr);
    Edge **edges = graph_get_edges(gr);
    if (!edges)
        return;

    for (int i = 0; i < edge_count; i++) {
        if (edges[i]) {
            free(edges[i]->label);
            free(edges[i]);
        }
    }
    free(edges);
}

/**
 * @brief Releases all graph-related resources allocated by the program.
 *
 * The correct order is:
 * 1. Save the node list BEFORE destroying the graph (we need graph_get_nodes).
 * 2. Free edge labels BEFORE destroying the graph (we need graph_get_edges).
 * 3. Call graph_free to destroy the internal graph structure.
 * 4. Free the node strings using the list saved in step 1.
 *
 * @param gr Graph instance.
 */
static void cleanup_graph(Graph gr) {
    if (!gr) return;

    /* Step 1: Save node list before the graph is destroyed */
    int node_count = graph_num_nodes(gr);
    void **nodes = graph_get_nodes(gr);

    /* Step 2: Free edge labels before the graph is destroyed */
    free_graph_labels(gr);

    /* Step 3: Destroy internal graph structure (hash tables, adj lists, struct) */
    graph_free(gr);

    /* Step 4: Now safely free the node strings */
    if (nodes) {
        for (int i = 0; i < node_count; i++) {
            free(nodes[i]);
        }
        free(nodes);
    }
}

/**
 * @brief Trims leading and trailing whitespace in place.
 *
 * @param str Mutable string buffer to trim.
 * @return Pointer to the trimmed string inside the original buffer.
 */
static char *trim_spaces(char *str) {
    char *end;

    while (*str && isspace((unsigned char)*str)) {
        str++;
    }

    if (*str == '\0')
        return str;

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) {
        *end = '\0';
        end--;
    }

    return str;
}

/**
 * @brief Duplicates a string using heap allocation.
 *
 * @param src Source string.
 * @return Newly allocated copy, or NULL on allocation failure.
 */
static char *dup_string(const char *src) {
    size_t len = strlen(src) + 1;
    char *out = (char *)malloc(len);
    if (!out)
        return NULL;
    memcpy(out, src, len);
    return out;
}

/**
 * @brief Fetches an existing node pointer or adds a new node copy.
 *
 * The function keeps a local map from string content to the allocated node key.
 *
 * @param map Hash table that maps node keys to themselves.
 * @param gr Graph to update.
 * @param name Node name (string content).
 * @return Pointer to the node key stored in the graph, or NULL on failure.
 */
static void *get_or_add_node(HashTable *map, Graph gr, const char *name) {
    void *existing = hash_table_get(map, name);
    if (existing)
        return existing;

    char *node_copy = dup_string(name);
    if (!node_copy)
        return NULL;

    if (!graph_add_node(gr, node_copy)) {
        free(node_copy);
        return NULL;
    }

    hash_table_put(map, node_copy, node_copy);
    return node_copy;
}

int parse_graph_csv(const char *path, Graph gr) {
    if (!path || !gr)
        return 0;

    FILE *file = fopen(path, "r");
    if (!file)
        return 0;

    HashTable *node_map = hash_table_create(compare_str, hash_str);
    if (!node_map) {
        fclose(file);
        return 0;
    }

    char line[2048];
    while (fgets(line, sizeof(line), file)) {
        char *first_comma = strchr(line, ',');
        if (!first_comma)
            continue;
        *first_comma = '\0';

        char *second_comma = strchr(first_comma + 1, ',');
        if (!second_comma)
            continue;
        *second_comma = '\0';

        char *place1 = trim_spaces(line);
        char *place2 = trim_spaces(first_comma + 1);
        char *dist_str = trim_spaces(second_comma + 1);

        if (*place1 == '\0' || *place2 == '\0' || *dist_str == '\0') {
            continue;
        }

        void *node1_ptr = get_or_add_node(node_map, gr, place1);
        if (!node1_ptr) {
            hash_table_free(node_map);
            fclose(file);
            return 0;
        }

        void *node2_ptr = get_or_add_node(node_map, gr, place2);
        if (!node2_ptr) {
            hash_table_free(node_map);
            fclose(file);
            return 0;
        }

        if (graph_is_labelled(gr)) {
            char *end_ptr = NULL;
            float dist = strtof(dist_str, &end_ptr);
            if (end_ptr == dist_str) {
                continue;
            }

            /* If edge already exists, skip it to avoid duplicate/leak */
            if (graph_contains_edge(gr, node1_ptr, node2_ptr)) {
                continue;
            }

            /* Allocate label only for new edges */
            float *dist_label = (float *)malloc(sizeof(float));
            if (!dist_label) {
                hash_table_free(node_map);
                fclose(file);
                return 0;
            }
            *dist_label = dist;

            if (!graph_add_edge(gr, node1_ptr, node2_ptr, dist_label)) {
                free(dist_label);
                hash_table_free(node_map);
                fclose(file);
                return 0;
            }
        } else {
            graph_add_edge(gr, node1_ptr, node2_ptr, NULL);
        }
    }

    fclose(file);
    hash_table_free(node_map);
    return 1;
}

/**
 * @brief Loads a labelled undirected graph from a CSV file.
 *
 * @param csv_path Path to the CSV file.
 * @return Graph instance on success, NULL on failure.
 */
static Graph load_graph_from_csv(const char *csv_path) {
    Graph gr = graph_create(1, 0, compare_str, hash_str);
    if (!gr)
        return NULL;

    if (!parse_graph_csv(csv_path, gr)) {
        cleanup_graph(gr);
        return NULL;
    }

    return gr;
}

/**
 * @brief Runs BFS starting from the given node name.
 *
 * @param gr Graph instance.
 * @param start_node_name Name of the starting node.
 * @return NULL-terminated array of visited nodes, or NULL on failure.
 */
static void **run_bfs(Graph gr, const char *start_node_name) {
    if (!graph_contains_node(gr, (void *)start_node_name))
        return NULL;

    return breadth_first_visit(gr, (void *)start_node_name, compare_str, hash_str);
}

/**
 * @brief Writes the BFS visit order to an output text file.
 *
 * @param output_path Destination file path.
 * @param visit_order NULL-terminated array of visited nodes.
 * @return 1 on success, 0 on failure.
 */
static int write_visit_order(const char *output_path, void **visit_order) {
    FILE *out = fopen(output_path, "w");
    if (!out)
        return 0;

    for (int i = 0; visit_order[i] != NULL; i++) {
        fprintf(out, "%s\n", (char *)visit_order[i]);
    }

    fclose(out);
    return 1;
}

/**
 * @brief Checks if input and output paths refer to the same file.
 *
 * @param path1 First path.
 * @param path2 Second path.
 * @return 1 if they refer to the same file, 0 otherwise.
 */
static int are_files_same(const char *path1, const char *path2) {
    struct stat stat1, stat2;
    if (stat(path1, &stat1) < 0 || stat(path2, &stat2) < 0) {
        return 0;
    }
    return (stat1.st_dev == stat2.st_dev) && (stat1.st_ino == stat2.st_ino);
}

/**
 * @brief Parses command line arguments.
 *
 * @param argc Argument count.
 * @param argv Argument vector.
 * @param csv_path Pointer to store input CSV path.
 * @param start_node_name Pointer to store start node name.
 * @param output_path Pointer to store output path.
 * @return 1 on success, 0 on failure.
 */
static int parse_arguments(int argc, char *argv[], const char **csv_path,
                          const char **start_node_name,
                          const char **output_path) {
    if (argc != 4) {
        fprintf(stderr,
                "Usage: %s <csv_file> <start_city> <output_file>\n",
                argv[0]);
        return 0;
    }

    *csv_path = argv[1];
    *start_node_name = argv[2];
    *output_path = argv[3];
    return 1;
}

int main(int argc, char *argv[]) {
    const char *csv_path = NULL;
    const char *start_node_name = NULL;
    const char *output_path = NULL;

    if (!parse_arguments(argc, argv, &csv_path, &start_node_name, &output_path)) {
        return 1;
    }

    if (are_files_same(csv_path, output_path)) {
        fprintf(stderr,
                "Error: Input file and output file cannot be the same file!\n");
        return 1;
    }

    Graph gr = load_graph_from_csv(csv_path);
    if (!gr) {
        fprintf(stderr, "Error: could not parse CSV file or create graph\n");
        return 1;
    }

    void **visit_order = run_bfs(gr, start_node_name);
    if (!visit_order) {
        fprintf(stderr, "Error: start node '%s' not found or BFS failed\n",
                start_node_name);
        cleanup_graph(gr);
        return 1;
    }

    if (!write_visit_order(output_path, visit_order)) {
        fprintf(stderr, "Error: could not open output file %s\n", output_path);
        free(visit_order);
        cleanup_graph(gr);
        return 1;
    }

    fprintf(stdout, "Result written to output file: %s\n", output_path);

    free(visit_order);
    cleanup_graph(gr);
    return 0;
}