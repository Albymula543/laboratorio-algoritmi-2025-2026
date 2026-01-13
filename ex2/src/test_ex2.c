#include "unity.h"
#include "hash_table.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>

// ============================================================================
// FUNZIONI HELPER PER I TEST
// ============================================================================

/**
 * Confronta due interi.
 */
int compare_int(const void* a, const void* b) {
    int ia = *(const int*)a;
    int ib = *(const int*)b;
    return ia - ib;
}

/**
 * Hash semplice per interi.
 */
unsigned long hash_int(const void* k) {
    return (unsigned long)(*(const int*)k);
}

/**
 * Confronta due stringhe.
 */
int compare_string(const void* a, const void* b) {
    return strcmp((const char*)a, (const char*)b);
}

/**
 * Hash djb2 per stringhe.
 */
unsigned long hash_string(const void* k) {
    unsigned long hash = 5381;
    int c;
    const char* str = (const char*)k;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c;
    return hash;
}

// ============================================================================
// SETUP E TEARDOWN
// ============================================================================

void setUp(void) {
    // Eseguito prima di ogni test
}

void tearDown(void) {
    // Eseguito dopo ogni test
}

// ============================================================================
// TEST BASE (Gruppo 0)
// ============================================================================

/**
 * Test 1: Creazione hash table.
 */
void test_create_hash_table(void) {
    HashTable* table = hash_table_create(compare_int, hash_int);
    TEST_ASSERT_NOT_NULL_MESSAGE(table, "La tabella non dovrebbe essere NULL");
    TEST_ASSERT_EQUAL_INT_MESSAGE(0, hash_table_size(table), "Dimensione iniziale deve essere 0");
    hash_table_free(table);
}

/**
 * Test 2: Inserimento e recupero base.
 */
void test_put_and_get(void) {
    HashTable* table = hash_table_create(compare_int, hash_int);
    int key = 42;
    int value = 100;
    
    hash_table_put(table, &key, &value);
    TEST_ASSERT_EQUAL_INT(1, hash_table_size(table));
    TEST_ASSERT_TRUE(hash_table_contains_key(table, &key));
    
    int* retrieved_val = (int*)hash_table_get(table, &key);
    TEST_ASSERT_NOT_NULL(retrieved_val);
    TEST_ASSERT_EQUAL_INT(100, *retrieved_val);
    
    hash_table_free(table);
}

/**
 * Test 3: Aggiornamento valore esistente.
 */
void test_update_value(void) {
    HashTable* table = hash_table_create(compare_int, hash_int);
    int key = 10;
    int val1 = 100;
    int val2 = 999;
    
    hash_table_put(table, &key, &val1);
    hash_table_put(table, &key, &val2);
    
    TEST_ASSERT_EQUAL_INT(1, hash_table_size(table));
    int* retrieved = (int*)hash_table_get(table, &key);
    TEST_ASSERT_EQUAL_INT(999, *retrieved);
    
    hash_table_free(table);
}

/**
 * Test 4: Rimozione elemento.
 */
void test_remove(void) {
    HashTable* table = hash_table_create(compare_int, hash_int);
    int key = 5;
    int val = 50;
    
    hash_table_put(table, &key, &val);
    hash_table_remove(table, &key);
    
    TEST_ASSERT_EQUAL_INT(0, hash_table_size(table));
    TEST_ASSERT_FALSE(hash_table_contains_key(table, &key));
    TEST_ASSERT_NULL(hash_table_get(table, &key));
    
    hash_table_free(table);
}

/**
 * Test 5: Chiave zero.
 */
void test_zero_key(void) {
    HashTable* t = hash_table_create(compare_int, hash_int);
    int k = 0, v = 1;
    hash_table_put(t, &k, &v);
    TEST_ASSERT_TRUE(hash_table_contains_key(t, &k));
    TEST_ASSERT_EQUAL_INT(1, *(int*)hash_table_get(t, &k));
    hash_table_free(t);
}

/**
 * Test 6: Chiave negativa.
 */
void test_negative_key(void) {
    HashTable* t = hash_table_create(compare_int, hash_int);
    int k = -5, v = 2;
    hash_table_put(t, &k, &v);
    TEST_ASSERT_TRUE(hash_table_contains_key(t, &k));
    hash_table_free(t);
}

/**
 * Test 7: Multipli inserimenti.
 */
void test_multiple_inserts(void) {
    HashTable* t = hash_table_create(compare_int, hash_int);
    int k1=1, v1=10, k2=2, v2=20, k3=3, v3=30;
    hash_table_put(t, &k1, &v1);
    hash_table_put(t, &k2, &v2);
    hash_table_put(t, &k3, &v3);
    TEST_ASSERT_EQUAL_INT(3, hash_table_size(t));
    hash_table_free(t);
}

/**
 * Test 8: Get su chiave inesistente.
 */
void test_get_nonexistent(void) {
    HashTable* t = hash_table_create(compare_int, hash_int);
    int k = 999;
    TEST_ASSERT_NULL(hash_table_get(t, &k));
    hash_table_free(t);
}

// ============================================================================
// FUNZIONE HASH PER FORZARE COLLISIONI
// ============================================================================

/**
 * Hash dummy che genera sempre collisioni.
 */
unsigned long hash_dummy_collision(const void* k) {
    (void)k;
    return 42; // Tutte le chiavi nello stesso bucket
}

// ============================================================================
// TEST COLLISIONI (Gruppo 2)
// ============================================================================

void test_collision_two_keys(void) {
    HashTable* t = hash_table_create(compare_int, hash_dummy_collision);
    int k1=1, v1=10, k2=2, v2=20;
    hash_table_put(t, &k1, &v1);
    hash_table_put(t, &k2, &v2);
    TEST_ASSERT_EQUAL_INT(2, hash_table_size(t));
    TEST_ASSERT_EQUAL_INT(10, *(int*)hash_table_get(t, &k1));
    TEST_ASSERT_EQUAL_INT(20, *(int*)hash_table_get(t, &k2));
    hash_table_free(t);
}

void test_collision_remove_first(void) {
    HashTable* t = hash_table_create(compare_int, hash_dummy_collision);
    int k1=1, k2=2, v=0;
    hash_table_put(t, &k1, &v);
    hash_table_put(t, &k2, &v);
    hash_table_remove(t, &k1);
    TEST_ASSERT_FALSE(hash_table_contains_key(t, &k1));
    TEST_ASSERT_TRUE(hash_table_contains_key(t, &k2));
    hash_table_free(t);
}

void test_collision_update(void) {
    HashTable* t = hash_table_create(compare_int, hash_dummy_collision);
    int k1=1, v1=10, v1_new=99, k2=2, v2=20;
    hash_table_put(t, &k1, &v1);
    hash_table_put(t, &k2, &v2);
    hash_table_put(t, &k1, &v1_new);
    TEST_ASSERT_EQUAL_INT(99, *(int*)hash_table_get(t, &k1));
    TEST_ASSERT_EQUAL_INT(20, *(int*)hash_table_get(t, &k2));
    hash_table_free(t);
}

/**
 * Test: Tre chiavi con lo stesso hash.
 */
void test_collision_three_keys(void) {
    HashTable* t = hash_table_create(compare_int, hash_dummy_collision);
    int k1 = 1, k2 = 2, k3 = 3;
    int v = 0;
    
    hash_table_put(t, &k1, &v);
    hash_table_put(t, &k2, &v);
    hash_table_put(t, &k3, &v);
    
    TEST_ASSERT_EQUAL_INT(3, hash_table_size(t));
    hash_table_free(t);
}

/**
 * Test: Rimozione del secondo elemento in collisione.
 */
void test_collision_remove_second(void) {
    HashTable* t = hash_table_create(compare_int, hash_dummy_collision);
    int k1 = 1, k2 = 2;
    int v = 0;
    
    hash_table_put(t, &k1, &v);
    hash_table_put(t, &k2, &v);
    hash_table_remove(t, &k2);
    
    TEST_ASSERT_TRUE(hash_table_contains_key(t, &k1));
    TEST_ASSERT_FALSE(hash_table_contains_key(t, &k2));
    
    hash_table_free(t);
}

/**
 * Test: Contains su tutti gli elementi in collisione.
 */
void test_collision_contains_all(void) {
    HashTable* t = hash_table_create(compare_int, hash_dummy_collision);
    int k1 = 1, k2 = 2, k3 = 3;
    int v = 0;
    
    hash_table_put(t, &k1, &v);
    hash_table_put(t, &k2, &v);
    hash_table_put(t, &k3, &v);
    
    TEST_ASSERT_TRUE(hash_table_contains_key(t, &k1));
    TEST_ASSERT_TRUE(hash_table_contains_key(t, &k2));
    TEST_ASSERT_TRUE(hash_table_contains_key(t, &k3));
    
    hash_table_free(t);
}

/**
 * Test: Rimozione di tutti gli elementi in collisione.
 */
void test_collision_remove_all(void) {
    HashTable* t = hash_table_create(compare_int, hash_dummy_collision);
    int k1 = 1, k2 = 2;
    int v = 0;
    
    hash_table_put(t, &k1, &v);
    hash_table_put(t, &k2, &v);
    hash_table_remove(t, &k1);
    hash_table_remove(t, &k2);
    
    TEST_ASSERT_EQUAL_INT(0, hash_table_size(t));
    hash_table_free(t);
}

/**
 * Test: Operazioni miste in collisione.
 */
void test_collision_mixed_ops(void) {
    HashTable* t = hash_table_create(compare_int, hash_dummy_collision);
    int k1 = 1, k2 = 2, k3 = 3;
    int v = 0;
    
    hash_table_put(t, &k1, &v);
    hash_table_put(t, &k2, &v);
    hash_table_remove(t, &k1);
    hash_table_put(t, &k3, &v);
    
    TEST_ASSERT_EQUAL_INT(2, hash_table_size(t));
    TEST_ASSERT_FALSE(hash_table_contains_key(t, &k1));
    TEST_ASSERT_TRUE(hash_table_contains_key(t, &k3));
    
    hash_table_free(t);
}

/**
 * Test: Update e rimozione in collisione.
 */
void test_collision_update_remove(void) {
    HashTable* t = hash_table_create(compare_int, hash_dummy_collision);
    int k1 = 1, v1 = 10, v1_new = 20;
    int k2 = 2, v2 = 30;
    
    hash_table_put(t, &k1, &v1);
    hash_table_put(t, &k2, &v2);
    hash_table_put(t, &k1, &v1_new);
    hash_table_remove(t, &k2);
    
    TEST_ASSERT_EQUAL_INT(1, hash_table_size(t));
    TEST_ASSERT_EQUAL_INT(20, *(int*)hash_table_get(t, &k1));
    
    hash_table_free(t);
}

/**
 * Test: Recupero valori corretti in caso di collisione.
 */
void test_collision_get_correct_value(void) {
    HashTable* t = hash_table_create(compare_int, hash_dummy_collision);
    int k1 = 11, v1 = 111;
    int k2 = 22, v2 = 222;
    
    hash_table_put(t, &k1, &v1);
    hash_table_put(t, &k2, &v2);
    
    TEST_ASSERT_EQUAL_INT(111, *(int*)hash_table_get(t, &k1));
    TEST_ASSERT_EQUAL_INT(222, *(int*)hash_table_get(t, &k2));
    
    hash_table_free(t);
}

// ============================================================================
// TEST KEYSET (Gruppo 3)
// ============================================================================

void test_keyset_empty(void) {
    HashTable* t = hash_table_create(compare_int, hash_int);
    void** keys = hash_table_keyset(t);
    // Con size 0, keyset può ritornare NULL
    if (keys) free(keys);
    hash_table_free(t);
}

void test_keyset_single(void) {
    HashTable* t = hash_table_create(compare_int, hash_int);
    int k=10, v=1;
    hash_table_put(t, &k, &v);
    void** keys = hash_table_keyset(t);
    TEST_ASSERT_NOT_NULL(keys);
    TEST_ASSERT_EQUAL_INT(10, *(int*)keys[0]);
    free(keys);
    hash_table_free(t);
}

void test_keyset_multiple(void) {
    HashTable* t = hash_table_create(compare_int, hash_int);
    int k1=1, k2=2, k3=3, v=0;
    hash_table_put(t, &k1, &v);
    hash_table_put(t, &k2, &v);
    hash_table_put(t, &k3, &v);
    void** keys = hash_table_keyset(t);
    TEST_ASSERT_NOT_NULL(keys);
    // Somma deve essere 6
    int sum = *(int*)keys[0] + *(int*)keys[1] + *(int*)keys[2];
    TEST_ASSERT_EQUAL_INT(6, sum);
    free(keys);
    hash_table_free(t);
}

/**
 * Test: Keyset dopo rimozione.
 */
void test_keyset_after_remove(void) {
    HashTable* t = hash_table_create(compare_int, hash_int);
    int k1 = 1, k2 = 2;
    int v = 0;
    
    hash_table_put(t, &k1, &v);
    hash_table_put(t, &k2, &v);
    hash_table_remove(t, &k1);
    
    void** keys = hash_table_keyset(t);
    TEST_ASSERT_NOT_NULL(keys);
    TEST_ASSERT_EQUAL_INT(2, *(int*)keys[0]);
    
    free(keys);
    hash_table_free(t);
}

/**
 * Test: Keyset dopo update.
 */
void test_keyset_after_update(void) {
    HashTable* t = hash_table_create(compare_int, hash_int);
    int k = 1, v1 = 10, v2 = 20;
    
    hash_table_put(t, &k, &v1);
    hash_table_put(t, &k, &v2);
    
    void** keys = hash_table_keyset(t);
    TEST_ASSERT_NOT_NULL(keys);
    TEST_ASSERT_EQUAL_INT(1, *(int*)keys[0]);
    
    free(keys);
    hash_table_free(t);
}

/**
 * Test: Verifica ordine keyset (somma per indipendenza dall'ordine).
 */
void test_keyset_check_content(void) {
    HashTable* t = hash_table_create(compare_int, hash_int);
    int k1 = 100, k2 = 200, k3 = 300;
    int v = 0;
    
    hash_table_put(t, &k1, &v);
    hash_table_put(t, &k2, &v);
    hash_table_put(t, &k3, &v);
    
    void** keys = hash_table_keyset(t);
    TEST_ASSERT_NOT_NULL(keys);
    
    // Somma deve essere 600 indipendentemente dall'ordine
    int sum = *(int*)keys[0] + *(int*)keys[1] + *(int*)keys[2];
    TEST_ASSERT_EQUAL_INT(600, sum);
    
    free(keys);
    hash_table_free(t);
}


// ============================================================================
// TEST STRINGHE (Gruppo 4)
// ============================================================================

void test_string_simple(void) {
    HashTable* t = hash_table_create(compare_string, hash_string);
    char* k = "hello";
    int v = 1;
    hash_table_put(t, k, &v);
    TEST_ASSERT_TRUE(hash_table_contains_key(t, k));
    TEST_ASSERT_EQUAL_INT(1, *(int*)hash_table_get(t, k));
    hash_table_free(t);
}

void test_string_multiple(void) {
    HashTable* t = hash_table_create(compare_string, hash_string);
    char* k1 = "foo";
    char* k2 = "bar";
    int v1 = 10, v2 = 20;
    hash_table_put(t, k1, &v1);
    hash_table_put(t, k2, &v2);
    TEST_ASSERT_EQUAL_INT(2, hash_table_size(t));
    TEST_ASSERT_EQUAL_INT(10, *(int*)hash_table_get(t, k1));
    TEST_ASSERT_EQUAL_INT(20, *(int*)hash_table_get(t, k2));
    hash_table_free(t);
}

/**
 * Test: Stringa vuota.
 */
void test_string_empty(void) {
    HashTable* t = hash_table_create(compare_string, hash_string);
    char* k = "";
    int v = 1;
    
    hash_table_put(t, k, &v);
    TEST_ASSERT_TRUE(hash_table_contains_key(t, k));
    
    hash_table_free(t);
}

/**
 * Test: Stringa lunga.
 */
void test_string_long(void) {
    HashTable* t = hash_table_create(compare_string, hash_string);
    char* k = "supercalifragilisticexpialidocious";
    int v = 1;
    
    hash_table_put(t, k, &v);
    TEST_ASSERT_TRUE(hash_table_contains_key(t, k));
    
    hash_table_free(t);
}

/**
 * Test: Caratteri speciali.
 */
void test_string_special_chars(void) {
    HashTable* t = hash_table_create(compare_string, hash_string);
    char* k = "!@#$%^&*()";
    int v = 1;
    
    hash_table_put(t, k, &v);
    TEST_ASSERT_TRUE(hash_table_contains_key(t, k));
    
    hash_table_free(t);
}

/**
 * Test: Update stringa.
 */
void test_string_update(void) {
    HashTable* t = hash_table_create(compare_string, hash_string);
    char* k = "key";
    int v1 = 1, v2 = 2;
    
    hash_table_put(t, k, &v1);
    hash_table_put(t, k, &v2);
    
    TEST_ASSERT_EQUAL_INT(2, *(int*)hash_table_get(t, k));
    
    hash_table_free(t);
}

/**
 * Test: Case sensitive (maiuscole/minuscole).
 */
void test_string_case_sensitive(void) {
    HashTable* t = hash_table_create(compare_string, hash_string);
    char* k1 = "Key";
    char* k2 = "key";
    int v1 = 1, v2 = 2;
    
    hash_table_put(t, k1, &v1);
    hash_table_put(t, k2, &v2);
    
    TEST_ASSERT_EQUAL_INT(2, hash_table_size(t));
    
    hash_table_free(t);
}

/**
 * Test: Rimozione stringa.
 */
void test_string_remove(void) {
    HashTable* t = hash_table_create(compare_string, hash_string);
    char* k = "deleteme";
    int v = 1;
    
    hash_table_put(t, k, &v);
    hash_table_remove(t, k);
    
    TEST_ASSERT_FALSE(hash_table_contains_key(t, k));
    
    hash_table_free(t);
}

/**
 * Test: Get su stringa non presente.
 */
void test_string_not_found(void) {
    HashTable* t = hash_table_create(compare_string, hash_string);
    char* k = "ghost";
    
    TEST_ASSERT_NULL(hash_table_get(t, k));
    
    hash_table_free(t);
}

/**
 * Test: Collisione stringhe con hash dummy.
 */
void test_string_collision_dummy(void) {
    HashTable* t = hash_table_create(compare_string, hash_dummy_collision);
    char* k1 = "A";
    char* k2 = "B";
    int v1 = 1, v2 = 2;
    
    hash_table_put(t, k1, &v1);
    hash_table_put(t, k2, &v2);
    
    TEST_ASSERT_EQUAL_INT(2, hash_table_size(t));
    TEST_ASSERT_EQUAL_INT(1, *(int*)hash_table_get(t, k1));
    TEST_ASSERT_EQUAL_INT(2, *(int*)hash_table_get(t, k2));
    
    hash_table_free(t);
}

// ============================================================================
// TEST STRESS (Gruppo 5)
// ============================================================================

/**
 * Test: 100 inserimenti.
 */
void test_stress_100_inserts(void) {
    HashTable* t = hash_table_create(compare_int, hash_int);
    int keys[100];
    int val = 0;
    
    for (int i = 0; i < 100; i++) {
        keys[i] = i;
        hash_table_put(t, &keys[i], &val);
    }
    
    TEST_ASSERT_EQUAL_INT(100, hash_table_size(t));
    
    hash_table_free(t);
}

/**
 * Test: 100 inserimenti e rimozioni.
 */
void test_stress_100_removes(void) {
    HashTable* t = hash_table_create(compare_int, hash_int);
    int keys[100];
    int val = 0;
    
    for (int i = 0; i < 100; i++) {
        keys[i] = i;
        hash_table_put(t, &keys[i], &val);
    }
    
    for (int i = 0; i < 100; i++) {
        hash_table_remove(t, &keys[i]);
    }
    
    TEST_ASSERT_EQUAL_INT(0, hash_table_size(t));
    
    hash_table_free(t);
}

/**
 * Test: Ri-inserimento ciclico.
 */
void test_stress_reinsert_cycle(void) {
    HashTable* t = hash_table_create(compare_int, hash_int);
    int k = 1, v = 0;
    
    for (int i = 0; i < 100; i++) {
        hash_table_put(t, &k, &v);
        hash_table_remove(t, &k);
    }
    
    TEST_ASSERT_EQUAL_INT(0, hash_table_size(t));
    
    hash_table_free(t);
}

/**
 * Test: Inserimento/rimozione alternati.
 */
void test_stress_alternating(void) {
    HashTable* t = hash_table_create(compare_int, hash_int);
    int k1 = 1, k2 = 2, v = 0;
    
    for (int i = 0; i < 50; i++) {
        hash_table_put(t, &k1, &v);
        hash_table_put(t, &k2, &v);
        hash_table_remove(t, &k1);
    }
    
    TEST_ASSERT_EQUAL_INT(1, hash_table_size(t)); // k2 rimane
    TEST_ASSERT_TRUE(hash_table_contains_key(t, &k2));
    
    hash_table_free(t);
}

/**
 * Test: Molti update sulla stessa chiave.
 */
void test_stress_many_updates(void) {
    HashTable* t = hash_table_create(compare_int, hash_int);
    int k = 1, v = 0;
    
    for (int i = 0; i < 100; i++) {
        v = i;
        hash_table_put(t, &k, &v);
    }
    
    TEST_ASSERT_EQUAL_INT(1, hash_table_size(t));
    TEST_ASSERT_EQUAL_INT(99, *(int*)hash_table_get(t, &k));
    
    hash_table_free(t);
}

// ============================================================================
// TEST EDGE CASES (Gruppo 6)
// ============================================================================

/**
 * Test: Get da tabella vuota.
 */
void test_empty_get(void) {
    HashTable* t = hash_table_create(compare_int, hash_int);
    int k = 1;
    
    TEST_ASSERT_NULL(hash_table_get(t, &k));
    
    hash_table_free(t);
}

/**
 * Test: Remove da tabella vuota.
 */
void test_empty_remove(void) {
    HashTable* t = hash_table_create(compare_int, hash_int);
    int k = 1;
    
    hash_table_remove(t, &k); // Non deve crashare
    TEST_ASSERT_EQUAL_INT(0, hash_table_size(t));
    
    hash_table_free(t);
}

/**
 * Test: Contains su tabella vuota.
 */
void test_empty_contains(void) {
    HashTable* t = hash_table_create(compare_int, hash_int);
    int k = 1;
    
    TEST_ASSERT_FALSE(hash_table_contains_key(t, &k));
    
    hash_table_free(t);
}

/**
 * Test: Size di tabella vuota.
 */
void test_empty_size(void) {
    HashTable* t = hash_table_create(compare_int, hash_int);
    
    TEST_ASSERT_EQUAL_INT(0, hash_table_size(t));
    
    hash_table_free(t);
}

/**
 * Test: Creazione e distruzione rapida (memory leak check).
 */
void test_rapid_create_free(void) {
    for (int i = 0; i < 10; i++) {
        HashTable* t = hash_table_create(compare_int, hash_int);
        TEST_ASSERT_NOT_NULL(t);
        hash_table_free(t);
    }
}


// ============================================================================
// MAIN
// ============================================================================

int main(void) {
    UNITY_BEGIN();
    
    // Test base
    RUN_TEST(test_create_hash_table);
    RUN_TEST(test_put_and_get);
    RUN_TEST(test_update_value);
    RUN_TEST(test_remove);
    RUN_TEST(test_zero_key);
    RUN_TEST(test_negative_key);
    RUN_TEST(test_multiple_inserts);
    RUN_TEST(test_get_nonexistent);

    // Test collisioni
    RUN_TEST(test_collision_two_keys);
    RUN_TEST(test_collision_remove_first);
    RUN_TEST(test_collision_update);
    RUN_TEST(test_collision_three_keys);
    RUN_TEST(test_collision_remove_second);
    RUN_TEST(test_collision_contains_all);
    RUN_TEST(test_collision_remove_all);
    RUN_TEST(test_collision_mixed_ops);
    RUN_TEST(test_collision_update_remove);
    RUN_TEST(test_collision_get_correct_value);

    // Test keyset
    RUN_TEST(test_keyset_empty);
    RUN_TEST(test_keyset_single);
    RUN_TEST(test_keyset_multiple);
    RUN_TEST(test_keyset_after_remove);
    RUN_TEST(test_keyset_after_update);
    RUN_TEST(test_keyset_check_content);
    
    // Test stringhe
    RUN_TEST(test_string_simple);
    RUN_TEST(test_string_multiple);
    RUN_TEST(test_string_empty);                    
    RUN_TEST(test_string_long);                   
    RUN_TEST(test_string_special_chars);            
    RUN_TEST(test_string_update);                
    RUN_TEST(test_string_case_sensitive);           
    RUN_TEST(test_string_remove);             
    RUN_TEST(test_string_not_found);                
    RUN_TEST(test_string_collision_dummy);

    // Test stress 
    RUN_TEST(test_stress_100_inserts);              
    RUN_TEST(test_stress_100_removes);             
    RUN_TEST(test_stress_reinsert_cycle);          
    RUN_TEST(test_stress_alternating);            
    RUN_TEST(test_stress_many_updates);        
    
    // Test edge case
    RUN_TEST(test_empty_get);                       
    RUN_TEST(test_empty_remove);               
    RUN_TEST(test_empty_contains);                 
    RUN_TEST(test_empty_size);                    
    RUN_TEST(test_rapid_create_free); 
    
    return UNITY_END();
}
