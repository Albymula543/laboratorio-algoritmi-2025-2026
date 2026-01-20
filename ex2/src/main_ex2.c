#define _POSIX_C_SOURCE 200809L

#include "hash_table.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// ============================================================================
// FUNZIONI DI SUPPORTO
// ============================================================================

/**
 * @brief Implementazione custom di strdup.
 */
static char* my_strdup(const char* s) {
    size_t len = strlen(s) + 1;
    char* new_str = (char*)malloc(len);
    if (new_str) {
        memcpy(new_str, s, len);
    }
    return new_str;
}

/**
 * @brief Confronta due stringhe.
 */
static int compare_string(const void* a, const void* b) {
    return strcmp((const char*)a, (const char*)b);
}

/**
 * @brief Calcola l'hash di una stringa (algoritmo djb2).
 */
static unsigned long hash_string(const void* a) {
    unsigned long hash = 5381;
    int c;
    const char* str = (const char*)a;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c;
    return hash;
}

/**
 * @brief Legge la prossima parola dal file carattere per carattere.
 */
static char* next_word(FILE* file) {
    char buffer[256];
    int index = 0;
    int c;

    while ((c = fgetc(file)) != EOF) {
        if (isalnum(c)) {
            if (index < 255) {
                buffer[index++] = tolower(c);
            }
        } else if (index > 0) {
            buffer[index] = '\0';
            return my_strdup(buffer);
        }
    }

    if (index > 0) {
        buffer[index] = '\0';
        return my_strdup(buffer);
    }

    return NULL;
}

/**
 * @brief Elabora il file e conta le frequenze delle parole.
 */
static void process_file(FILE* file, HashTable* ht, int min_len) {
    char* word;
    
    while ((word = next_word(file)) != NULL) {
        if ((int)strlen(word) >= min_len) {
            int* count = (int*)hash_table_get(ht, word);
            if (count) {
                (*count)++;
                free(word);
            } else {
                int* new_count = (int*)malloc(sizeof(int));
                if (new_count) {
                    *new_count = 1;
                    hash_table_put(ht, word, new_count);
                } else {
                    free(word);
                }
            }
        } else {
            free(word);
        }
    }
}

/**
 * @brief Trova la parola con frequenza massima.
 */
static void find_max_frequency(HashTable* ht, char** out_max_word, int* out_max_freq) {
    void** keys = hash_table_keyset(ht);
    int size = hash_table_size(ht);
    char* max_word = NULL;
    int max_freq = 0;

    if (keys) {
        for (int i = 0; i < size; ++i) {
            char* key = (char*)keys[i];
            int* val = (int*)hash_table_get(ht, key);
            if (val && *val > max_freq) {
                max_freq = *val;
                max_word = key;
            }
        }
        free(keys);
    }

    *out_max_word = max_word;
    *out_max_freq = max_freq;
}

/**
 * @brief Pulisce la hash table liberando chiavi e valori.
 */
static void cleanup_hash_table(HashTable* ht) {
    void** keys = hash_table_keyset(ht);
    int size = hash_table_size(ht);

    if (keys) {
        for (int i = 0; i < size; ++i) {
            char* key = (char*)keys[i];
            int* val = (int*)hash_table_get(ht, key);
            free(key);
            free(val);
        }
        free(keys);
    }

    hash_table_free(ht);
}

// ============================================================================
// MAIN
// ============================================================================

int main(int argc, char* argv[]) {
    const char* file_path;
    int min_len;
    FILE* file;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <file_path> <min_length>\n", argv[0]);
        return EXIT_FAILURE;
    }

    file_path = argv[1];
    min_len = atoi(argv[2]);
    
    if (min_len < 0) {
        fprintf(stderr, "Error: min_length must be non-negative\n");
        return EXIT_FAILURE;
    }

    file = fopen(file_path, "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    HashTable* ht = hash_table_create(compare_string, hash_string);
    if (!ht) {
        fprintf(stderr, "Failed to create hash table\n");
        fclose(file);
        return EXIT_FAILURE;
    }

    process_file(file, ht, min_len);
    fclose(file);

    char* max_word = NULL;
    int max_freq = 0;
    find_max_frequency(ht, &max_word, &max_freq);

    if (max_word) {
        printf("Most frequent word (>= %d chars): '%s' (%d times)\n", 
               min_len, max_word, max_freq);
    } else {
        printf("No words found with length >= %d\n", min_len);
    }

    cleanup_hash_table(ht);
    
    return EXIT_SUCCESS;
}
