#ifndef HASH_TABLE_H
#define HASH_TABLE_H

/**
 * @file hash_table.h
 * @brief Interface for HashTable from Exercise 2.
 * 
 * This header re-declares only the HashTable functions needed
 * by the Priority Queue implementation. The actual implementation
 * is provided by ../ex2/src/hash_table.c and will be linked during compilation.
 */

/**
 * @brief Opaque structure for Hash Table (defined in ex2).
 */
typedef struct HashTable HashTable;

/**
 * @brief Creates a new Hash Table.
 * 
 * @param f1 Comparison function (returns 0 if keys are equal).
 * @param f2 Hash function (returns unsigned long hash value).
 * @return Pointer to new HashTable, or NULL on error.
 */
HashTable* hash_table_create(int (*f1)(const void*, const void*), 
                             unsigned long (*f2)(const void*));

/**
 * @brief Inserts or updates a key-value pair in the table.
 * 
 * @param table The hash table.
 * @param key The key to insert.
 * @param value The value to associate with the key.
 */
void hash_table_put(HashTable* table, const void* key, const void* value);

/**
 * @brief Retrieves the value associated with a key.
 * 
 * @param table The hash table.
 * @param key The key to search for.
 * @return The value associated with the key, or NULL if not found.
 */
void* hash_table_get(const HashTable* table, const void* key);

/**
 * @brief Checks if a key is present in the table.
 * 
 * @param table The hash table.
 * @param key The key to check.
 * @return 1 if key exists, 0 otherwise.
 */
int hash_table_contains_key(const HashTable* table, const void* key);

/**
 * @brief Removes a key-value pair from the table.
 * 
 * @param table The hash table.
 * @param key The key to remove.
 */
void hash_table_remove(HashTable* table, const void* key);

/**
 * @brief Frees all memory allocated by the hash table.
 * 
 * @param table The hash table to free.
 */
void hash_table_free(HashTable* table);

#endif // HASH_TABLE_H
