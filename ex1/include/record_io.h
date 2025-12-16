#ifndef RECORD_IO_H
#define RECORD_IO_H

#include "record.h"
#include <stdio.h>

/**
 * @brief Read the next record from a binary stream.
 *
 * @param file Stream opened in binary read mode positioned at a record boundary.
 * @param record Output buffer that receives the decoded record.
 * @return 1 if a record was read, 0 on end-of-file, -1 on error (invalid file or I/O failure).
 */
int read_record(FILE *file, Record *record);

/**
 * @brief Write a record to a binary stream in the expected 36-byte layout.
 *
 * @param file Stream opened in binary write mode.
 * @param record Record to serialize.
 * @return 0 on success, -1 if the stream is invalid or the write fails.
 */
int write_record(FILE *file, const Record *record);

/**
 * @brief Print a record in human-readable text form to stdout.
 *
 * @param record Record to display. The function does nothing if NULL.
 */
void print_record(const Record *record);

/**
 * @brief Save an array of records to a binary file using ::write_record.
 *
 * @param file Output stream opened in binary write mode.
 * @param records Array of records to persist (can be NULL only if @p count is 0).
 * @param count Number of elements in @p records.
 * @return 0 on success, -1 on invalid arguments or write failure.
 */
int save_records_to_file(FILE *file, const Record *records, size_t count);

/**
 * @brief Load all records contained in a binary file.
 *
 * @param file Input stream positioned at the beginning of the dataset.
 * @param records Output pointer that receives the allocated array (caller must free).
 * @param count Output pointer that receives the number of records read.
 * @return 0 on success, -1 on invalid arguments, malformed file size or I/O errors.
 */
int load_records_from_file(FILE *file, Record **records, size_t *count);

#endif