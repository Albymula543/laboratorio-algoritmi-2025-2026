#ifndef SORT_RECORDS_H
#define SORT_RECORDS_H

#include <stdio.h>
#include <stddef.h>

/**
 * @brief Sorts records from a binary file and saves them to another file.
 * 
 * This function reads records from infile, sorts them according to the specified
 * field using the hybrid sort algorithm with threshold k, and writes the sorted
 * records to outfile.
 * 
 * @param infile Input binary file containing records to sort.
 * @param outfile Output binary file where sorted records will be saved.
 * @param field Field to use as sort key (1=id, 2=field1, 3=field2, 4=field3).
 * @param k Threshold for hybrid sort algorithm.
 * @return 0 on success, -1 on error.
 */
int sort_records(FILE *infile, FILE *outfile, size_t field, size_t k);

#endif
