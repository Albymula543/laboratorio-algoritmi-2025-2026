#include "../lib/unity/unity.h"
#include "../include/hybridsort.h"
#include "../include/quicksort.h"
#include "../include/selectionsort.h"
#include "../include/comparators.h"
#include "../include/record.h"
#include "../include/utils.h"
#include <stdlib.h>
#include <string.h>

/* ========================================
 * COMPARATOR HELPERS FOR TESTING
 * ======================================== */

int compare_int(const void *a, const void *b) {
    int ia = *(const int *)a;
    int ib = *(const int *)b;
    return (ia > ib) - (ia < ib);
}

int compare_float(const void *a, const void *b) {
    float fa = *(const float *)a;
    float fb = *(const float *)b;
    if (fa < fb) return -1;
    if (fa > fb) return 1;
    return 0;
}

/* ========================================
 * HELPER FUNCTIONS
 * ======================================== */

int is_sorted_int(int *arr, size_t n) {
    for (size_t i = 1; i < n; i++) {
        if (arr[i] < arr[i-1]) return 0;
    }
    return 1;
}

int is_sorted_float(float *arr, size_t n) {
    for (size_t i = 1; i < n; i++) {
        if (arr[i] < arr[i-1]) return 0;
    }
    return 1;
}

int is_sorted_records_by_id(Record *arr, size_t n) {
    for (size_t i = 1; i < n; i++) {
        if (arr[i].id < arr[i-1].id) return 0;
    }
    return 1;
}

/* ========================================
 * TEST SETUP AND TEARDOWN
 * ======================================== */

void setUp(void) {
    // Setup code before each test (if needed)
}

void tearDown(void) {
    // Cleanup code after each test (if needed)
}

/* ========================================
 * SELECTIONSORT TESTS
 * ======================================== */

void test_selectionsort_empty_array(void) {
    int arr[1];
    selectionsort(arr, 0, sizeof(int), compare_int);
    TEST_PASS();
}

void test_selectionsort_single_element(void) {
    int arr[] = {42};
    selectionsort(arr, 1, sizeof(int), compare_int);
    TEST_ASSERT_EQUAL_INT(42, arr[0]);
}

void test_selectionsort_already_sorted(void) {
    int arr[] = {1, 2, 3, 4, 5};
    selectionsort(arr, 5, sizeof(int), compare_int);
    TEST_ASSERT_TRUE(is_sorted_int(arr, 5));
}

void test_selectionsort_reverse_sorted(void) {
    int arr[] = {5, 4, 3, 2, 1};
    selectionsort(arr, 5, sizeof(int), compare_int);
    TEST_ASSERT_TRUE(is_sorted_int(arr, 5));
    TEST_ASSERT_EQUAL_INT(1, arr[0]);
    TEST_ASSERT_EQUAL_INT(5, arr[4]);
}

void test_selectionsort_with_duplicates(void) {
    int arr[] = {3, 1, 4, 1, 5, 9, 2, 6, 5};
    selectionsort(arr, 9, sizeof(int), compare_int);
    TEST_ASSERT_TRUE(is_sorted_int(arr, 9));
}

void test_selectionsort_random_integers(void) {
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    selectionsort(arr, 7, sizeof(int), compare_int);
    TEST_ASSERT_TRUE(is_sorted_int(arr, 7));
    TEST_ASSERT_EQUAL_INT(11, arr[0]);
    TEST_ASSERT_EQUAL_INT(90, arr[6]);
}

/* ========================================
 * QUICKSORT TESTS
 * ======================================== */

void test_quicksort_empty_array(void) {
    int arr[1];
    quicksort(arr, 0, sizeof(int), compare_int);
    TEST_PASS();
}

void test_quicksort_single_element(void) {
    int arr[] = {42};
    quicksort(arr, 1, sizeof(int), compare_int);
    TEST_ASSERT_EQUAL_INT(42, arr[0]);
}

void test_quicksort_already_sorted(void) {
    int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    quicksort(arr, 10, sizeof(int), compare_int);
    TEST_ASSERT_TRUE(is_sorted_int(arr, 10));
}

void test_quicksort_reverse_sorted(void) {
    int arr[] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    quicksort(arr, 10, sizeof(int), compare_int);
    TEST_ASSERT_TRUE(is_sorted_int(arr, 10));
}

void test_quicksort_all_duplicates(void) {
    int arr[] = {5, 5, 5, 5, 5, 5, 5};
    quicksort(arr, 7, sizeof(int), compare_int);
    TEST_ASSERT_TRUE(is_sorted_int(arr, 7));
}

void test_quicksort_large_array(void) {
    int n = 1000;
    int *arr = (int *)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        arr[i] = n - i;
    }
    quicksort(arr, n, sizeof(int), compare_int);
    TEST_ASSERT_TRUE(is_sorted_int(arr, n));
    free(arr);
}

/* ========================================
 * HYBRIDSORT TESTS
 * ======================================== */

void test_hybridsort_k_equals_0(void) {
    int arr[] = {5, 2, 8, 1, 9};
    hybridsort(arr, 5, sizeof(int), 0, compare_int);
    TEST_ASSERT_TRUE(is_sorted_int(arr, 5));
}

void test_hybridsort_k_equals_array_size(void) {
    int arr[] = {5, 2, 8, 1, 9};
    hybridsort(arr, 5, sizeof(int), 5, compare_int);
    TEST_ASSERT_TRUE(is_sorted_int(arr, 5));
}

void test_hybridsort_k_greater_than_array_size(void) {
    int arr[] = {5, 2, 8, 1, 9};
    hybridsort(arr, 5, sizeof(int), 100, compare_int);
    TEST_ASSERT_TRUE(is_sorted_int(arr, 5));
}

void test_hybridsort_k_equals_10(void) {
    int arr[] = {64, 34, 25, 12, 22, 11, 90, 88, 45, 50, 33, 17, 8};
    hybridsort(arr, 13, sizeof(int), 10, compare_int);
    TEST_ASSERT_TRUE(is_sorted_int(arr, 13));
}

void test_hybridsort_k_equals_50(void) {
    int n = 100;
    int *arr = (int *)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        arr[i] = n - i;
    }
    hybridsort(arr, n, sizeof(int), 50, compare_int);
    TEST_ASSERT_TRUE(is_sorted_int(arr, n));
    free(arr);
}

void test_hybridsort_empty_array(void) {
    int arr[1];
    hybridsort(arr, 0, sizeof(int), 10, compare_int);
    TEST_PASS();
}

void test_hybridsort_single_element(void) {
    int arr[] = {42};
    hybridsort(arr, 1, sizeof(int), 10, compare_int);
    TEST_ASSERT_EQUAL_INT(42, arr[0]);
}

void test_hybridsort_with_floats(void) {
    float arr[] = {3.14f, 2.71f, 1.41f, 1.73f, 2.23f};
    hybridsort(arr, 5, sizeof(float), 3, compare_float);
    TEST_ASSERT_TRUE(is_sorted_float(arr, 5));
}

/* ========================================
 * RECORD COMPARATOR TESTS
 * ======================================== */

void test_compare_record_id(void) {
    Record r1 = {100, 0.0f, 0, ""};
    Record r2 = {200, 0.0f, 0, ""};
    TEST_ASSERT_TRUE(compare_record_id(&r1, &r2) < 0);
    TEST_ASSERT_TRUE(compare_record_id(&r2, &r1) > 0);
    TEST_ASSERT_EQUAL_INT(0, compare_record_id(&r1, &r1));
}

void test_compare_record_field1(void) {
    Record r1 = {0, 1.5f, 0, ""};
    Record r2 = {0, 2.5f, 0, ""};
    TEST_ASSERT_TRUE(compare_record_field1(&r1, &r2) < 0);
    TEST_ASSERT_TRUE(compare_record_field1(&r2, &r1) > 0);
    TEST_ASSERT_EQUAL_INT(0, compare_record_field1(&r1, &r1));
}

void test_compare_record_field2(void) {
    Record r1 = {0, 0.0f, -100, ""};
    Record r2 = {0, 0.0f, 100, ""};
    TEST_ASSERT_TRUE(compare_record_field2(&r1, &r2) < 0);
    TEST_ASSERT_TRUE(compare_record_field2(&r2, &r1) > 0);
    TEST_ASSERT_EQUAL_INT(0, compare_record_field2(&r1, &r1));
}

void test_compare_record_field3(void) {
    Record r1 = {0, 0.0f, 0, "apple"};
    Record r2 = {0, 0.0f, 0, "banana"};
    TEST_ASSERT_TRUE(compare_record_field3(&r1, &r2) < 0);
    TEST_ASSERT_TRUE(compare_record_field3(&r2, &r1) > 0);
    TEST_ASSERT_EQUAL_INT(0, compare_record_field3(&r1, &r1));
}

/* ========================================
 * RECORD SORTING TESTS
 * ======================================== */

void test_hybridsort_records_by_id(void) {
    Record arr[] = {
        {300, 1.0f, 10, "test"},
        {100, 2.0f, 20, "test"},
        {200, 3.0f, 30, "test"}
    };
    hybridsort(arr, 3, sizeof(Record), 2, compare_record_id);
    TEST_ASSERT_TRUE(is_sorted_records_by_id(arr, 3));
    TEST_ASSERT_EQUAL_UINT64(100, arr[0].id);
    TEST_ASSERT_EQUAL_UINT64(200, arr[1].id);
    TEST_ASSERT_EQUAL_UINT64(300, arr[2].id);
}

/* ========================================
 * UTILS TESTS
 * ======================================== */

void test_swap_integers(void) {
    int a = 10, b = 20;
    swap(&a, &b, sizeof(int));
    TEST_ASSERT_EQUAL_INT(20, a);
    TEST_ASSERT_EQUAL_INT(10, b);
}

void test_swap_floats(void) {
    float a = 1.5f, b = 2.5f;
    swap(&a, &b, sizeof(float));
    TEST_ASSERT_EQUAL_FLOAT(2.5f, a);
    TEST_ASSERT_EQUAL_FLOAT(1.5f, b);
}

void test_swap_records(void) {
    Record a = {100, 1.0f, 10, "first"};
    Record b = {200, 2.0f, 20, "second"};
    swap(&a, &b, sizeof(Record));
    TEST_ASSERT_EQUAL_UINT64(200, a.id);
    TEST_ASSERT_EQUAL_UINT64(100, b.id);
}

/* ========================================
 * MAIN TEST RUNNER
 * ======================================== */

int main(void) {
    UNITY_BEGIN();
    
    // SelectionSort tests
    RUN_TEST(test_selectionsort_empty_array);
    RUN_TEST(test_selectionsort_single_element);
    RUN_TEST(test_selectionsort_already_sorted);
    RUN_TEST(test_selectionsort_reverse_sorted);
    RUN_TEST(test_selectionsort_with_duplicates);
    RUN_TEST(test_selectionsort_random_integers);
    
    // QuickSort tests
    RUN_TEST(test_quicksort_empty_array);
    RUN_TEST(test_quicksort_single_element);
    RUN_TEST(test_quicksort_already_sorted);
    RUN_TEST(test_quicksort_reverse_sorted);
    RUN_TEST(test_quicksort_all_duplicates);
    RUN_TEST(test_quicksort_large_array);
    
    // HybridSort tests
    RUN_TEST(test_hybridsort_k_equals_0);
    RUN_TEST(test_hybridsort_k_equals_array_size);
    RUN_TEST(test_hybridsort_k_greater_than_array_size);
    RUN_TEST(test_hybridsort_k_equals_10);
    RUN_TEST(test_hybridsort_k_equals_50);
    RUN_TEST(test_hybridsort_empty_array);
    RUN_TEST(test_hybridsort_single_element);
    RUN_TEST(test_hybridsort_with_floats);
    
    // Record comparator tests
    RUN_TEST(test_compare_record_id);
    RUN_TEST(test_compare_record_field1);
    RUN_TEST(test_compare_record_field2);
    RUN_TEST(test_compare_record_field3);
    
    // Record sorting tests
    RUN_TEST(test_hybridsort_records_by_id);
    
    // Utils tests
    RUN_TEST(test_swap_integers);
    RUN_TEST(test_swap_floats);
    RUN_TEST(test_swap_records);
    
    return UNITY_END();
}
