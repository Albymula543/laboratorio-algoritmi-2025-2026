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

// Stub implementations for other functions (will be implemented in next commits)

void hash_table_put(HashTable* table, const void* key, const void* value) {
    // TODO: To be implemented
    (void)table;
    (void)key;
    (void)value;
}

void* hash_table_get(const HashTable* table, const void* key) {
    // TODO: To be implemented
    (void)table;
    (void)key;
    return NULL;
}

int hash_table_contains_key(const HashTable* table, const void* key) {
    // TODO: To be implemented
    (void)table;
    (void)key;
    return 0;
}

void hash_table_remove(HashTable* table, const void* key) {
    // TODO: To be implemented
    (void)table;
    (void)key;
}

int hash_table_size(const HashTable* table) {
    // TODO: To be implemented
    (void)table;
    return 0;
}

void** hash_table_keyset(const HashTable* table) {
    // TODO: To be implemented
    (void)table;
    return NULL;
}

void hash_table_free(HashTable* table) {
    // TODO: To be implemented
    (void)table;
}
