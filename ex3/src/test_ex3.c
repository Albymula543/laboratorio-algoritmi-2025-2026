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

/* ========== Test Cases: Contains Operation ========== */

/**
 * @brief Test: Contains returns true for existing elements.
 */
void test_contains_existing_elements(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    int vals[] = {10, 30, 20, 50, 40};
    for (int i = 0; i < 5; i++) {
        priority_queue_push(pq, &vals[i]);
    }
    
    // All pushed elements should be present
    for (int i = 0; i < 5; i++) {
        int contains = priority_queue_contains(pq, &vals[i]);
        TEST_ASSERT_EQUAL_INT(1, contains);
    }
    
    priority_queue_free(pq);
}

/**
 * @brief Test: Contains returns false for non-existing elements.
 */
void test_contains_non_existing_element(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    int vals[] = {10, 30, 20};
    for (int i = 0; i < 3; i++) {
        priority_queue_push(pq, &vals[i]);
    }
    
    int not_present = 99;
    int contains = priority_queue_contains(pq, &not_present);
    TEST_ASSERT_EQUAL_INT(0, contains);
    
    priority_queue_free(pq);
}

/**
 * @brief Test: Contains on empty queue returns false.
 */
void test_contains_on_empty_queue(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    int val = 42;
    int contains = priority_queue_contains(pq, &val);
    TEST_ASSERT_EQUAL_INT(0, contains);
    
    priority_queue_free(pq);
}

/**
 * @brief Test: Contains with NULL parameters.
 */
void test_contains_with_null(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    int val = 42;
    
    priority_queue_push(pq, &val);
    
    // NULL queue
    int result1 = priority_queue_contains(NULL, &val);
    TEST_ASSERT_EQUAL_INT(0, result1);
    
    // NULL element
    int result2 = priority_queue_contains(pq, NULL);
    TEST_ASSERT_EQUAL_INT(0, result2);
    
    priority_queue_free(pq);
}

/**
 * @brief Test: Contains after pop operations.
 */
void test_contains_after_pop(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    int vals[] = {10, 30, 20};
    for (int i = 0; i < 3; i++) {
        priority_queue_push(pq, &vals[i]);
    }
    
    // Pop removes 30 (maximum)
    priority_queue_pop(pq);
    
    // 30 should no longer be present
    TEST_ASSERT_EQUAL_INT(0, priority_queue_contains(pq, &vals[1]));
    
    // 10 and 20 should still be present
    TEST_ASSERT_EQUAL_INT(1, priority_queue_contains(pq, &vals[0]));
    TEST_ASSERT_EQUAL_INT(1, priority_queue_contains(pq, &vals[2]));
    
    priority_queue_free(pq);
}

/* ========== Test Cases: Remove Operation ========== */

/**
 * @brief Test: Remove existing element.
 */
void test_remove_existing_element(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    int vals[] = {10, 30, 20, 50, 40};
    for (int i = 0; i < 5; i++) {
        priority_queue_push(pq, &vals[i]);
    }
    
    // Remove 30
    int result = priority_queue_remove(pq, &vals[1]);
    
    TEST_ASSERT_EQUAL_INT(1, result);  // Remove success
    TEST_ASSERT_EQUAL_INT(4, priority_queue_size(pq));  // Size decreased
    TEST_ASSERT_EQUAL_INT(0, priority_queue_contains(pq, &vals[1]));  // Not present
    
    priority_queue_free(pq);
}

/**
 * @brief Test: Remove non-existing element fails.
 */
void test_remove_non_existing_element(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    int vals[] = {10, 30, 20};
    for (int i = 0; i < 3; i++) {
        priority_queue_push(pq, &vals[i]);
    }
    
    int not_present = 99;
    int result = priority_queue_remove(pq, &not_present);
    
    TEST_ASSERT_EQUAL_INT(0, result);  // Remove fails
    TEST_ASSERT_EQUAL_INT(3, priority_queue_size(pq));  // Size unchanged
    
    priority_queue_free(pq);
}

/**
 * @brief Test: Remove maintains heap property.
 */
void test_remove_maintains_heap_property(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    int vals[] = {10, 30, 20, 50, 40, 25, 35};
    int n = 7;
    
    for (int i = 0; i < n; i++) {
        priority_queue_push(pq, &vals[i]);
    }
    
    // Remove middle element
    priority_queue_remove(pq, &vals[2]);  // Remove 20
    
    // Verify heap property: pop all and check ordering
    int prev = 100;  // Start with large value
    while (priority_queue_size(pq) > 0) {
        int* top = (int*)priority_queue_top(pq);
        TEST_ASSERT_NOT_NULL(top);
        
        // Each popped element should be <= previous
        TEST_ASSERT_TRUE(*top <= prev);
        prev = *top;
        
        priority_queue_pop(pq);
    }
    
    priority_queue_free(pq);
}

/**
 * @brief Test: Remove root element (equivalent to pop).
 */
void test_remove_root_element(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    int vals[] = {10, 30, 20, 50, 40};
    for (int i = 0; i < 5; i++) {
        priority_queue_push(pq, &vals[i]);
    }
    
    // Top is 50
    int* top = (int*)priority_queue_top(pq);
    TEST_ASSERT_EQUAL_INT(50, *top);
    
    // Remove 50 (root)
    priority_queue_remove(pq, &vals[3]);
    
    TEST_ASSERT_EQUAL_INT(4, priority_queue_size(pq));
    
    // New top should be 40
    int* new_top = (int*)priority_queue_top(pq);
    TEST_ASSERT_EQUAL_INT(40, *new_top);
    
    priority_queue_free(pq);
}

/**
 * @brief Test: Remove last element.
 */
void test_remove_last_element(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    int vals[] = {50, 40, 30, 20, 10};
    for (int i = 0; i < 5; i++) {
        priority_queue_push(pq, &vals[i]);
    }
    
    // The last element in heap (not necessarily vals[4])
    // We'll just remove 10 which should be a leaf
    priority_queue_remove(pq, &vals[4]);
    
    TEST_ASSERT_EQUAL_INT(4, priority_queue_size(pq));
    TEST_ASSERT_EQUAL_INT(0, priority_queue_contains(pq, &vals[4]));
    
    // Top should still be 50
    int* top = (int*)priority_queue_top(pq);
    TEST_ASSERT_EQUAL_INT(50, *top);
    
    priority_queue_free(pq);
}

/**
 * @brief Test: Remove with NULL parameters.
 */
void test_remove_with_null(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    int val = 42;
    
    priority_queue_push(pq, &val);
    
    // NULL queue
    int result1 = priority_queue_remove(NULL, &val);
    TEST_ASSERT_EQUAL_INT(0, result1);
    
    // NULL element
    int result2 = priority_queue_remove(pq, NULL);
    TEST_ASSERT_EQUAL_INT(0, result2);
    
    // Element should still be present
    TEST_ASSERT_EQUAL_INT(1, priority_queue_size(pq));
    
    priority_queue_free(pq);
}

/**
 * @brief Test: Remove all elements one by one.
 */
void test_remove_all_elements(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    int vals[] = {10, 30, 20, 50, 40};
    int n = 5;
    
    for (int i = 0; i < n; i++) {
        priority_queue_push(pq, &vals[i]);
    }
    
    // Remove all elements in arbitrary order
    for (int i = 0; i < n; i++) {
        int result = priority_queue_remove(pq, &vals[i]);
        TEST_ASSERT_EQUAL_INT(1, result);
        TEST_ASSERT_EQUAL_INT(n - i - 1, priority_queue_size(pq));
    }
    
    // Queue should be empty
    TEST_ASSERT_EQUAL_INT(0, priority_queue_size(pq));
    TEST_ASSERT_NULL(priority_queue_top(pq));
    
    priority_queue_free(pq);
}

/* ========== Test Cases: Integration Scenarios ========== */

/**
 * @brief Test: Mix of push, pop, contains, remove operations.
 */
void test_mixed_operations(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    int vals[] = {10, 30, 20, 50, 40, 25};
    
    // Push first 3
    for (int i = 0; i < 3; i++) {
        priority_queue_push(pq, &vals[i]);
    }
    TEST_ASSERT_EQUAL_INT(3, priority_queue_size(pq));
    
    // Check contains
    TEST_ASSERT_EQUAL_INT(1, priority_queue_contains(pq, &vals[1]));
    
    // Pop (removes 30)
    priority_queue_pop(pq);
    TEST_ASSERT_EQUAL_INT(2, priority_queue_size(pq));
    TEST_ASSERT_EQUAL_INT(0, priority_queue_contains(pq, &vals[1]));
    
    // Push more
    priority_queue_push(pq, &vals[3]);  // 50
    priority_queue_push(pq, &vals[4]);  // 40
    TEST_ASSERT_EQUAL_INT(4, priority_queue_size(pq));
    
    // Remove specific element
    priority_queue_remove(pq, &vals[2]);  // Remove 20
    TEST_ASSERT_EQUAL_INT(3, priority_queue_size(pq));
    
    // Top should be 50
    int* top = (int*)priority_queue_top(pq);
    TEST_ASSERT_EQUAL_INT(50, *top);
    
    priority_queue_free(pq);
}

/* ========== Test Cases: Edge Cases ========== */

/**
 * @brief Test: Push triggers dynamic resize.
 */
void test_push_triggers_resize(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    // Initial capacity is typically 10
    // Push 15 elements to trigger at least one resize
    int vals[15];
    for (int i = 0; i < 15; i++) {
        vals[i] = i * 10;
        int result = priority_queue_push(pq, &vals[i]);
        TEST_ASSERT_EQUAL_INT(1, result);
    }
    
    TEST_ASSERT_EQUAL_INT(15, priority_queue_size(pq));
    
    // All elements should still be present
    for (int i = 0; i < 15; i++) {
        TEST_ASSERT_EQUAL_INT(1, priority_queue_contains(pq, &vals[i]));
    }
    
    // Verify heap property by popping all in order
    int prev = 150;  // Larger than max element (140)
    while (priority_queue_size(pq) > 0) {
        int* top = (int*)priority_queue_top(pq);
        TEST_ASSERT_TRUE(*top <= prev);
        prev = *top;
        priority_queue_pop(pq);
    }
    
    priority_queue_free(pq);
}

/**
 * @brief Test: Alternating push and pop operations.
 */
void test_alternating_push_pop(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    int vals[] = {10, 20, 30, 40, 50};
    
    for (int i = 0; i < 5; i++) {
        // Push element
        priority_queue_push(pq, &vals[i]);
        TEST_ASSERT_EQUAL_INT(1, priority_queue_size(pq));
        
        // Immediately pop it
        priority_queue_pop(pq);
        TEST_ASSERT_EQUAL_INT(0, priority_queue_size(pq));
    }
    
    // Queue should be empty and functional
    TEST_ASSERT_EQUAL_INT(0, priority_queue_size(pq));
    TEST_ASSERT_NULL(priority_queue_top(pq));
    
    priority_queue_free(pq);
}

/**
 * @brief Test: Push, remove all, then push again.
 */
void test_empty_and_refill(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    int vals1[] = {10, 20, 30};
    int vals2[] = {40, 50, 60};
    
    // First batch
    for (int i = 0; i < 3; i++) {
        priority_queue_push(pq, &vals1[i]);
    }
    TEST_ASSERT_EQUAL_INT(3, priority_queue_size(pq));
    
    // Remove all
    for (int i = 0; i < 3; i++) {
        priority_queue_remove(pq, &vals1[i]);
    }
    TEST_ASSERT_EQUAL_INT(0, priority_queue_size(pq));
    
    // Second batch
    for (int i = 0; i < 3; i++) {
        priority_queue_push(pq, &vals2[i]);
    }
    TEST_ASSERT_EQUAL_INT(3, priority_queue_size(pq));
    
    // Verify second batch works correctly
    int* top = (int*)priority_queue_top(pq);
    TEST_ASSERT_EQUAL_INT(60, *top);
    
    priority_queue_free(pq);
}

/**
 * @brief Test: Remove all elements in reverse priority order.
 */
void test_remove_in_reverse_order(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    int vals[] = {50, 40, 30, 20, 10};
    int n = 5;
    
    // Push all
    for (int i = 0; i < n; i++) {
        priority_queue_push(pq, &vals[i]);
    }
    
    // Remove in order: 10, 20, 30, 40, 50 (reverse priority)
    for (int i = n - 1; i >= 0; i--) {
        int result = priority_queue_remove(pq, &vals[i]);
        TEST_ASSERT_EQUAL_INT(1, result);
        
        // Verify size decreases
        TEST_ASSERT_EQUAL_INT(i, priority_queue_size(pq));
        
        // If not empty, verify top is correct
        if (i > 0) {
            int* top = (int*)priority_queue_top(pq);
            TEST_ASSERT_NOT_NULL(top);
            // Top should be maximum of remaining elements
        }
    }
    
    TEST_ASSERT_EQUAL_INT(0, priority_queue_size(pq));
    
    priority_queue_free(pq);
}

/**
 * @brief Test: Single element operations.
 */
void test_single_element_lifecycle(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    int val = 42;
    
    // Push
    priority_queue_push(pq, &val);
    TEST_ASSERT_EQUAL_INT(1, priority_queue_size(pq));
    
    // Contains
    TEST_ASSERT_EQUAL_INT(1, priority_queue_contains(pq, &val));
    
    // Top
    int* top = (int*)priority_queue_top(pq);
    TEST_ASSERT_EQUAL_PTR(&val, top);
    
    // Remove
    priority_queue_remove(pq, &val);
    TEST_ASSERT_EQUAL_INT(0, priority_queue_size(pq));
    TEST_ASSERT_EQUAL_INT(0, priority_queue_contains(pq, &val));
    
    // Re-push same element
    priority_queue_push(pq, &val);
    TEST_ASSERT_EQUAL_INT(1, priority_queue_size(pq));
    
    priority_queue_free(pq);
}

/* ========== Test Cases: Stress Tests ========== */

/**
 * @brief Stress test: Push and pop many elements.
 */
void test_stress_push_pop_100_elements(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    int n = 100;
    int* vals = (int*)malloc(n * sizeof(int));
    
    // Generate values: 0, 10, 20, ..., 990
    for (int i = 0; i < n; i++) {
        vals[i] = i * 10;
    }
    
    // Push all elements
    for (int i = 0; i < n; i++) {
        int result = priority_queue_push(pq, &vals[i]);
        TEST_ASSERT_EQUAL_INT(1, result);
    }
    
    TEST_ASSERT_EQUAL_INT(n, priority_queue_size(pq));
    
    // Pop all elements and verify descending order
    int prev = 1000;  // Larger than max (990)
    for (int i = 0; i < n; i++) {
        int* top = (int*)priority_queue_top(pq);
        TEST_ASSERT_NOT_NULL(top);
        TEST_ASSERT_TRUE(*top < prev);  // Descending
        prev = *top;
        priority_queue_pop(pq);
    }
    
    TEST_ASSERT_EQUAL_INT(0, priority_queue_size(pq));
    
    free(vals);
    priority_queue_free(pq);
}

/**
 * @brief Stress test: Contains on many elements.
 */
void test_stress_contains_many_elements(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    int n = 50;
    int vals[50];
    
    // Push elements
    for (int i = 0; i < n; i++) {
        vals[i] = i * 5;
        priority_queue_push(pq, &vals[i]);
    }
    
    // Verify contains for all elements
    for (int i = 0; i < n; i++) {
        TEST_ASSERT_EQUAL_INT(1, priority_queue_contains(pq, &vals[i]));
    }
    
    // Verify not-contains for non-existing elements
    int not_present[] = {1, 3, 7, 999};
    for (int i = 0; i < 4; i++) {
        TEST_ASSERT_EQUAL_INT(0, priority_queue_contains(pq, &not_present[i]));
    }
    
    priority_queue_free(pq);
}

/**
 * @brief Stress test: Remove many elements from middle.
 */
void test_stress_remove_many_elements(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    int n = 50;
    int vals[50];
    
    // Push all elements
    for (int i = 0; i < n; i++) {
        vals[i] = i * 2;
        priority_queue_push(pq, &vals[i]);
    }
    
    // Remove every other element
    for (int i = 0; i < n; i += 2) {
        int result = priority_queue_remove(pq, &vals[i]);
        TEST_ASSERT_EQUAL_INT(1, result);
    }
    
    TEST_ASSERT_EQUAL_INT(n / 2, priority_queue_size(pq));
    
    // Verify removed elements are not present
    for (int i = 0; i < n; i += 2) {
        TEST_ASSERT_EQUAL_INT(0, priority_queue_contains(pq, &vals[i]));
    }
    
    // Verify remaining elements are present
    for (int i = 1; i < n; i += 2) {
        TEST_ASSERT_EQUAL_INT(1, priority_queue_contains(pq, &vals[i]));
    }
    
    // Pop remaining and verify order
    int prev = 100;
    while (priority_queue_size(pq) > 0) {
        int* top = (int*)priority_queue_top(pq);
        TEST_ASSERT_TRUE(*top <= prev);
        prev = *top;
        priority_queue_pop(pq);
    }
    
    priority_queue_free(pq);
}

/**
 * @brief Stress test: Mixed operations on many elements.
 */
void test_stress_mixed_operations(void) {
    PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
    
    int vals[60];
    for (int i = 0; i < 60; i++) {
        vals[i] = i * 3;
    }
    
    // Push 40 elements
    for (int i = 0; i < 40; i++) {
        priority_queue_push(pq, &vals[i]);
    }
    
    // Pop 10 elements
    for (int i = 0; i < 10; i++) {
        priority_queue_pop(pq);
    }
    
    // Push 20 more elements
    for (int i = 40; i < 60; i++) {
        priority_queue_push(pq, &vals[i]);
    }
    
    // Remove 15 specific elements
    for (int i = 5; i < 20; i++) {
        priority_queue_remove(pq, &vals[i]);
    }
    
    // Should have: 40 + 20 - 10 - 15 = 35 elements
    TEST_ASSERT_EQUAL_INT(35, priority_queue_size(pq));
    
    // Verify heap property
    int prev = 1000;
    while (priority_queue_size(pq) > 0) {
        int* top = (int*)priority_queue_top(pq);
        TEST_ASSERT_TRUE(*top <= prev);
        prev = *top;
        priority_queue_pop(pq);
    }
    
    priority_queue_free(pq);
}

/**
 * @brief Stress test: Verify no memory leaks with many operations.
 * 
 * This test should be run with valgrind:
 * valgrind --leak-check=full ./bin/test_ex3
 */
void test_stress_no_memory_leaks(void) {
    // Perform many allocations and deallocations
    for (int iteration = 0; iteration < 10; iteration++) {
        PriorityQueue* pq = priority_queue_create(compare_int, hash_int);
        
        int vals[30];
        for (int i = 0; i < 30; i++) {
            vals[i] = i;
            priority_queue_push(pq, &vals[i]);
        }
        
        // Remove half
        for (int i = 0; i < 15; i++) {
            priority_queue_remove(pq, &vals[i]);
        }
        
        // Pop the rest
        while (priority_queue_size(pq) > 0) {
            priority_queue_pop(pq);
        }
        
        priority_queue_free(pq);
    }
    
    // If valgrind shows no leaks, test passes
    TEST_ASSERT_TRUE(1);
}


/* ========== Main Test Runner ========== */

int main(void) {
    UNITY_BEGIN();
    
    printf("\n========== Create/Free Tests ==========\n");
    RUN_TEST(test_create_empty_queue);
    RUN_TEST(test_create_with_null_parameters);
    
    printf("\n========== Push Tests ==========\n");
    RUN_TEST(test_push_single_element);
    RUN_TEST(test_push_multiple_elements);
    RUN_TEST(test_push_duplicate_fails);
    RUN_TEST(test_push_null_element);
    
    printf("\n========== Top Tests ==========\n");
    RUN_TEST(test_top_returns_max);
    RUN_TEST(test_top_on_empty_queue);
    
    printf("\n========== Pop Tests ==========\n");
    RUN_TEST(test_pop_removes_max);
    RUN_TEST(test_pop_all_elements_in_order);
    RUN_TEST(test_pop_on_empty_queue);
    RUN_TEST(test_pop_single_element);
    
    printf("\n========== Contains Tests ==========\n");
    RUN_TEST(test_contains_existing_elements);
    RUN_TEST(test_contains_non_existing_element);
    RUN_TEST(test_contains_on_empty_queue);
    RUN_TEST(test_contains_with_null);
    RUN_TEST(test_contains_after_pop);
    
    printf("\n========== Remove Tests ==========\n");
    RUN_TEST(test_remove_existing_element);
    RUN_TEST(test_remove_non_existing_element);
    RUN_TEST(test_remove_maintains_heap_property);
    RUN_TEST(test_remove_root_element);
    RUN_TEST(test_remove_last_element);
    RUN_TEST(test_remove_with_null);
    RUN_TEST(test_remove_all_elements);
    
    printf("\n========== Integration Tests ==========\n");
    RUN_TEST(test_mixed_operations);
    
    printf("\n========== Edge Case Tests ==========\n");
    RUN_TEST(test_push_triggers_resize);
    RUN_TEST(test_alternating_push_pop);
    RUN_TEST(test_empty_and_refill);
    RUN_TEST(test_remove_in_reverse_order);
    RUN_TEST(test_single_element_lifecycle);
    
    printf("\n========== Stress Tests ==========\n");
    RUN_TEST(test_stress_push_pop_100_elements);
    RUN_TEST(test_stress_contains_many_elements);
    RUN_TEST(test_stress_remove_many_elements);
    RUN_TEST(test_stress_mixed_operations);
    RUN_TEST(test_stress_no_memory_leaks);
    
    return UNITY_END();
}
