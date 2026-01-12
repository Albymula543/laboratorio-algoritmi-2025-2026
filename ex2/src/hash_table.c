#include "hash_table.h"
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 16
#define LOAD_FACTOR_THRESHOLD 0.75

/**
 * Node structure for collision handling using chaining.
 */
typedef struct Node {
    void* key;
    void* value;
    struct Node* next;
} Node;

/**
 * HashTable structure with buckets array and metadata.
 */
typedef struct HashTable {
    Node** buckets;           // Array of linked lists
    size_t capacity;          // Total number of buckets
    size_t size;              // Number of elements stored
    int (*compare)(const void*, const void*);  // Key comparison function
    unsigned long (*hash)(const void*);        // Hash function
} HashTable;

/**
 * Raddoppia la capacità della tabella e ridistribuisce gli elementi.
 */
static void resize(HashTable* table) {
    size_t new_capacity = table->capacity * 2;
    Node** new_buckets = (Node**)calloc(new_capacity, sizeof(Node*));
    if (!new_buckets) {
        return; // Mantiene la vecchia tabella se fallisce l'allocazione
    }

    // Ridistribuisce tutti gli elementi nei nuovi bucket
    for (size_t i = 0; i < table->capacity; i++) {
        Node* current = table->buckets[i];
        while (current) {
            Node* next = current->next;
            unsigned long hash_val = table->hash(current->key);
            size_t new_index = hash_val % new_capacity;
            current->next = new_buckets[new_index];
            new_buckets[new_index] = current;
            current = next;
        }
    }

    free(table->buckets);
    table->buckets = new_buckets;
    table->capacity = new_capacity;
}


/**
 * Creates a new hash table.
 * 
 * @param f1 Function pointer used to compare two keys (returns 0 if equal, non-zero otherwise).
 * @param f2 Function pointer used to compute the hash of a key (returns an unsigned long).
 * @return A pointer to the newly allocated HashTable, or NULL on error.
 */
HashTable* hash_table_create(int (*f1)(const void*, const void*), unsigned long (*f2)(const void*)) {
    if (!f1 || !f2) {
        return NULL;
    }

    HashTable* table = (HashTable*)malloc(sizeof(HashTable));
    if (!table) {
        return NULL;
    }

    table->capacity = INITIAL_CAPACITY;
    table->size = 0;
    table->compare = f1;
    table->hash = f2;
    table->buckets = (Node**)calloc(table->capacity, sizeof(Node*));
    
    if (!table->buckets) {
        free(table);
        return NULL;
    }

    return table;
}

/**
 * Inserisce o aggiorna una coppia chiave-valore.
 */
void hash_table_put(HashTable* table, const void* key, const void* value) {
    if (!table) {
        return;
    }

    // Controlla se serve il resize
    if ((double)table->size / table->capacity >= LOAD_FACTOR_THRESHOLD) {
        resize(table);
    }

    unsigned long hash_val = table->hash(key);
    size_t index = hash_val % table->capacity;
    Node* current = table->buckets[index];

    // Cerca se la chiave esiste già
    while (current) {
        if (table->compare(current->key, key) == 0) {
            current->value = (void*)value; // Aggiorna valore
            return;
        }
        current = current->next;
    }

    // Chiave non trovata, inserisce nuovo nodo
    Node* new_node = (Node*)malloc(sizeof(Node));
    if (!new_node) {
        return;
    }

    new_node->key = (void*)key;
    new_node->value = (void*)value;
    new_node->next = table->buckets[index];
    table->buckets[index] = new_node;
    table->size++;
}

/**
 * Recupera il valore associato a una chiave.
 */

 void* hash_table_get(const HashTable* table, const void* key) {
    if (!table) {
        return NULL;
    }

    unsigned long hash_val = table->hash(key);
    size_t index = hash_val % table->capacity;
    Node* current = table->buckets[index];

    while (current) {
        if (table->compare(current->key, key) == 0) {
            return current->value;
        }
        current = current->next;
    }

    return NULL;
}

/**
 * Verifica se una chiave è presente.
 */
int hash_table_contains_key(const HashTable* table, const void* key) {
    if (!table) {
        return 0;
    }

    unsigned long hash_val = table->hash(key);
    size_t index = hash_val % table->capacity;
    Node* current = table->buckets[index];

    while (current) {
        if (table->compare(current->key, key) == 0) {
            return 1;
        }
        current = current->next;
    }

    return 0;
}


/**
 * Rimuove una chiave e il suo valore dalla tabella.
 */
void hash_table_remove(HashTable* table, const void* key) {
    if (!table) {
        return;
    }

    unsigned long hash_val = table->hash(key);
    size_t index = hash_val % table->capacity;
    Node* current = table->buckets[index];
    Node* prev = NULL;

    while (current) {
        if (table->compare(current->key, key) == 0) {
            // Trovato il nodo da rimuovere
            if (prev) {
                prev->next = current->next;
            } else {
                table->buckets[index] = current->next;
            }
            free(current);
            table->size--;
            return;
        }
        prev = current;
        current = current->next;
    }
}


/**
 * Ritorna il numero di elementi nella tabella.
 */
int hash_table_size(const HashTable* table) {
    return table ? (int)table->size : 0;
}

/**
 * Ritorna un array con tutte le chiavi.
 */
void** hash_table_keyset(const HashTable* table) {
    if (!table || table->size == 0) {
        return NULL;
    }

    void** keys = (void**)malloc(table->size * sizeof(void*));
    if (!keys) {
        return NULL;
    }

    size_t k = 0;
    for (size_t i = 0; i < table->capacity; i++) {
        Node* current = table->buckets[i];
        while (current) {
            keys[k++] = current->key;
            current = current->next;
        }
    }

    return keys;
}

/**
 * Libera tutta la memoria della hash table.
 */
void hash_table_free(HashTable* table) {
    if (!table) {
        return;
    }

    for (size_t i = 0; i < table->capacity; i++) {
        Node* current = table->buckets[i];
        while (current) {
            Node* next = current->next;
            free(current);
            current = next;
        }
    }

    free(table->buckets);
    free(table);
}
