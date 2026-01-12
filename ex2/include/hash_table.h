#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stddef.h>

/**
 * Opaque structure for the Hash Table.
 * The implementation details are hidden in the .c file.
 */
typedef struct HashTable HashTable;

/**
 * Creates a new hash table.
 * 
 * @param f1 Function pointer used to compare two keys (returns 0 if equal, non-zero otherwise).
 * @param f2 Function pointer used to compute the hash of a key (returns an unsigned long).
 * @return A pointer to the newly allocated HashTable, or NULL on error.
 */
HashTable* hash_table_create(int (*f1)(const void*, const void*), unsigned long (*f2)(const void*));

/**
 * Inserts a key-value pair into the table.
 * If the key already exists, updates the value.
 * 
 * @param table The hash table.
 * @param key The key to insert.
 * @param value The value to associate with the key.
 */
void hash_table_put(HashTable* table, const void* key, const void* value);

/**
 * Retrieves the value associated with a given key.
 * 
 * @param table The hash table.
 * @param key The key to search.
 * @return The value associated with the key, or NULL if the key is not present.
 */
void* hash_table_get(const HashTable* table, const void* key);

/**
 * Checks whether a key is present in the table.
 * 
 * @param table The hash table.
 * @param key The key to search.
 * @return 1 if the key exists, 0 otherwise.
 */
int hash_table_contains_key(const HashTable* table, const void* key);

/**
 * Removes the key (and its value) from the table.
 * Does nothing if the key does not exist.
 * 
 * @param table The hash table.
 * @param key The key to remove.
 */
void hash_table_remove(HashTable* table, const void* key);

/**
 * Returns the number of elements currently in the table.
 * Must run in O(1) time.
 * 
 * @param table The hash table.
 * @return The number of elements.
 */
int hash_table_size(const HashTable* table);

/**
 * Returns an array containing all keys in the table.
 * The array must be dynamically allocated and freed by the caller.
 * The order of keys is not guaranteed.
 * 
 * @param table The hash table.
 * @return An array of pointers (void**) to the keys, or NULL if empty.
 */
void** hash_table_keyset(const HashTable* table);

/**
 * Frees all memory used by the hash table.
 * Note: The memory management of keys and values (if dynamically allocated)
 * depends on the specific implementation or must be handled externally,
 * but the table structure itself is destroyed.
 * 
 * @param table The hash table to destroy.
 */
void hash_table_free(HashTable* table);

#endif // HASH_TABLE_H
