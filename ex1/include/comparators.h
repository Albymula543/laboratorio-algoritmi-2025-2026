#ifndef COMPARATORS_H
#define COMPARATORS_H

#include "record.h"

/**
 * @brief Compares two records by their id field.
 * 
 * @param a Pointer to the first Record.
 * @param b Pointer to the second Record.
 * @return Negative if a->id < b->id, 0 if equal, positive if a->id > b->id.
 */
int compare_record_id(const void *a, const void *b);

/**
 * @brief Compares two records by their field1 (float).
 * 
 * @param a Pointer to the first Record.
 * @param b Pointer to the second Record.
 * @return Negative if a->field1 < b->field1, 0 if equal, positive if a->field1 > b->field1.
 */
int compare_record_field1(const void *a, const void *b);

/**
 * @brief Compares two records by their field2 (int64_t).
 * 
 * @param a Pointer to the first Record.
 * @param b Pointer to the second Record.
 * @return Negative if a->field2 < b->field2, 0 if equal, positive if a->field2 > b->field2.
 */
int compare_record_field2(const void *a, const void *b);

/**
 * @brief Compares two records by their field3 (string).
 * 
 * @param a Pointer to the first Record.
 * @param b Pointer to the second Record.
 * @return Negative if a->field3 < b->field3 lexicographically, 0 if equal, positive otherwise.
 */
int compare_record_field3(const void *a, const void *b);

#endif
