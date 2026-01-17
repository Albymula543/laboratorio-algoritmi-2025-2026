/**
 * @file test_ex3.c
 * @brief Unit tests for Priority Queue implementation.
 * 
 * Tests verify:
 * - Basic operations (create, push, pop, top, size)
 * - Heap property maintenance
 * - Edge cases (empty queue, NULL parameters)
 * - Integration scenarios
 * 
 * Uses Unity testing framework.
 */

#include "../lib/unity/unity.h"
#include "../include/priority_queue.h"
#include <stdlib.h>
#include <stdio.h>

/* ========== Test Helper Functions ========== */

/**
 * @brief Comparison function for integers (max-heap).
 * 
 * Returns:
 * - positive if *a > *b (a has higher priority)
 * - negative if *a < *b (b has higher priority)
 * - zero if *a == *b (equal priority)
 */
int compare_int(const void* a, const void* b) {
    int val_a = *(const int*)a;
    int val_b = *(const int*)b;
    return val_a - val_b;
}

/**
 * @brief Hash function for integers.
 * 
 * Simple hash: return the integer value itself.
 */
unsigned long hash_int(const void* key) {
    return (unsigned long)(*(const int*)key);
}

/* ========== Unity Setup/Teardown ========== */

void setUp(void) {
    // Eseguito prima di ogni test
    // Nessuna inizializzazione globale necessaria
}

void tearDown(void) {
    // Eseguito dopo ogni test
    // Nessun cleanup globale necessario
}

/* ========== Test Cases: Create/Free ========== */

/**
 * @brief Test: Create empty queue and verify initial state.
 */
void test_create_empty_queue(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    TEST_ASSERT_NOT_NULL(pq);
    TEST_ASSERT_EQUAL_INT(0, priority_queue_size(pq));
    TEST_ASSERT_NULL(priority_queue_top(pq));
    
    priority_queue_free(pq);
}

/**
 * @brief Test: Create with NULL parameters should fail.
 */
void test_create_with_null_parameters(void) {
    PriorityQueue* pq1 = priority_queue_create(NULL, hash_int);
    TEST_ASSERT_NULL(pq1);
    
    PriorityQueue* pq2 = priority_queue_create(compare_int, NULL);
    TEST_ASSERT_NULL(pq2);
    
    PriorityQueue* pq3 = priority_queue_create(NULL, NULL);
    TEST_ASSERT_NULL(pq3);
}

/* ========== Test Cases: Push Operation ========== */

/**
 * @brief Test: Push single element.
 */
void test_push_single_element(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    int val = 42;
    
    int result = priority_queue_push(pq, &val);
    
    TEST_ASSERT_EQUAL_INT(1, result);  // Push success
    TEST_ASSERT_EQUAL_INT(1, priority_queue_size(pq));
    TEST_ASSERT_EQUAL_PTR(&val, priority_queue_top(pq));
    
    priority_queue_free(pq);
}

/**
 * @brief Test: Push multiple elements, verify max is always on top.
 */
void test_push_multiple_elements(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    int vals[] = {10, 30, 20, 50, 40};
    int n = 5;
    
    // Push all elements
    for (int i = 0; i < n; i++) {
        int result = priority_queue_push(pq, &vals[i]);
        TEST_ASSERT_EQUAL_INT(1, result);
    }
    
    TEST_ASSERT_EQUAL_INT(5, priority_queue_size(pq));
    
    // Top should be 50 (maximum)
    int* top = (int*)priority_queue_top(pq);
    TEST_ASSERT_NOT_NULL(top);
    TEST_ASSERT_EQUAL_INT(50, *top);
    
    priority_queue_free(pq);
}

/**
 * @brief Test: Push duplicate element should fail.
 */
void test_push_duplicate_fails(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    int val = 42;
    
    int result1 = priority_queue_push(pq, &val);
    TEST_ASSERT_EQUAL_INT(1, result1);  // First push OK
    
    int result2 = priority_queue_push(pq, &val);
    TEST_ASSERT_EQUAL_INT(0, result2);  // Duplicate push FAIL
    
    TEST_ASSERT_EQUAL_INT(1, priority_queue_size(pq));  // Size unchanged
    
    priority_queue_free(pq);
}

/**
 * @brief Test: Push NULL element should fail.
 */
void test_push_null_element(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    int result = priority_queue_push(pq, NULL);
    TEST_ASSERT_EQUAL_INT(0, result);
    TEST_ASSERT_EQUAL_INT(0, priority_queue_size(pq));
    
    priority_queue_free(pq);
}

/* ========== Test Cases: Top Operation ========== */

/**
 * @brief Test: Top returns highest priority element.
 */
void test_top_returns_max(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    int vals[] = {25, 10, 50, 30, 40};
    for (int i = 0; i < 5; i++) {
        priority_queue_push(pq, &vals[i]);
    }
    
    int* top = (int*)priority_queue_top(pq);
    TEST_ASSERT_NOT_NULL(top);
    TEST_ASSERT_EQUAL_INT(50, *top);
    
    // Top should not remove element
    TEST_ASSERT_EQUAL_INT(5, priority_queue_size(pq));
    
    priority_queue_free(pq);
}

/**
 * @brief Test: Top on empty queue returns NULL.
 */
void test_top_on_empty_queue(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    void* top = priority_queue_top(pq);
    TEST_ASSERT_NULL(top);
    
    priority_queue_free(pq);
}

/* ========== Test Cases: Pop Operation ========== */

/**
 * @brief Test: Pop removes highest priority element.
 */
void test_pop_removes_max(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    int vals[] = {10, 30, 20, 50, 40};
    for (int i = 0; i < 5; i++) {
        priority_queue_push(pq, &vals[i]);
    }
    
    // Top should be 50
    int* top1 = (int*)priority_queue_top(pq);
    TEST_ASSERT_EQUAL_INT(50, *top1);
    
    // Pop removes 50
    priority_queue_pop(pq);
    TEST_ASSERT_EQUAL_INT(4, priority_queue_size(pq));
    
    // New top should be 40 (second largest)
    int* top2 = (int*)priority_queue_top(pq);
    TEST_ASSERT_EQUAL_INT(40, *top2);
    
    priority_queue_free(pq);
}

/**
 * @brief Test: Pop all elements in priority order.
 */
void test_pop_all_elements_in_order(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    int vals[] = {10, 30, 20, 50, 40};
    int expected_order[] = {50, 40, 30, 20, 10};
    int n = 5;
    
    // Push all
    for (int i = 0; i < n; i++) {
        priority_queue_push(pq, &vals[i]);
    }
    
    // Pop all and verify order
    for (int i = 0; i < n; i++) {
        int* top = (int*)priority_queue_top(pq);
        TEST_ASSERT_NOT_NULL(top);
        TEST_ASSERT_EQUAL_INT(expected_order[i], *top);
        priority_queue_pop(pq);
    }
    
    // Queue should be empty
    TEST_ASSERT_EQUAL_INT(0, priority_queue_size(pq));
    TEST_ASSERT_NULL(priority_queue_top(pq));
    
    priority_queue_free(pq);
}

/**
 * @brief Test: Pop on empty queue should not crash.
 */
void test_pop_on_empty_queue(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    // Pop on empty queue (should do nothing)
    priority_queue_pop(pq);
    TEST_ASSERT_EQUAL_INT(0, priority_queue_size(pq));
    
    priority_queue_free(pq);
}

/**
 * @brief Test: Pop single element empties queue.
 */
void test_pop_single_element(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    int val = 42;
    
    priority_queue_push(pq, &val);
    TEST_ASSERT_EQUAL_INT(1, priority_queue_size(pq));
    
    priority_queue_pop(pq);
    TEST_ASSERT_EQUAL_INT(0, priority_queue_size(pq));
    TEST_ASSERT_NULL(priority_queue_top(pq));
    
    priority_queue_free(pq);
}

/* ========== Main Test Runner ========== */

int main(void) {
    UNITY_BEGIN();
    
    // Create/Free tests
    RUN_TEST(test_create_empty_queue);
    RUN_TEST(test_create_with_null_parameters);
    
    // Push tests
    RUN_TEST(test_push_single_element);
    RUN_TEST(test_push_multiple_elements);
    RUN_TEST(test_push_duplicate_fails);
    RUN_TEST(test_push_null_element);
    
    // Top tests
    RUN_TEST(test_top_returns_max);
    RUN_TEST(test_top_on_empty_queue);
    
    // Pop tests
    RUN_TEST(test_pop_removes_max);
    RUN_TEST(test_pop_all_elements_in_order);
    RUN_TEST(test_pop_on_empty_queue);
    RUN_TEST(test_pop_single_element);
    
    return UNITY_END();
}
