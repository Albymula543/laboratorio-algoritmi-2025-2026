#include "../include/sort_records.h"
#include "../include/record.h"
#include "../include/record_io.h"
#include "../include/hybridsort.h"
#include "../include/comparators.h"
#include <stdlib.h>
#include <time.h>

int sort_records(FILE *infile, FILE *outfile, size_t field, size_t k) {
    if (!infile || !outfile) return -1;
    if (field < 1 || field > 4) return -1;
    
    // Load records from file
    Record *records = NULL;
    size_t count = 0;
    
    printf("Loading records from file...\n");
    if (load_records_from_file(infile, &records, &count) < 0) {
        fprintf(stderr, "Error: Failed to load records from file\n");
        return -1;
    }
    
    printf("Loaded %zu records\n", count);
    
    // Select appropriate comparator based on field
    int (*comparator)(const void *, const void *) = NULL;
    
    switch (field) {
        case 1:
            comparator = compare_record_id;
            printf("Sorting by ID...\n");
            break;
        case 2:
            comparator = compare_record_field1;
            printf("Sorting by Field1 (float)...\n");
            break;
        case 3:
            comparator = compare_record_field2;
            printf("Sorting by Field2 (int64)...\n");
            break;
        case 4:
            comparator = compare_record_field3;
            printf("Sorting by Field3 (string)...\n");
            break;
    }
    
    // Sort records using hybrid sort
    clock_t start = clock();
    hybridsort(records, count, sizeof(Record), k, comparator);
    clock_t end = clock();
    
    double elapsed_time = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Sorting completed in %.3f seconds (k=%zu)\n", elapsed_time, k);
    
    // Save sorted records to output file
    printf("Saving sorted records to file...\n");
    if (save_records_to_file(outfile, records, count) < 0) {
        fprintf(stderr, "Error: Failed to save records to file\n");
        free(records);
        return -1;
    }
    
    printf("Successfully saved %zu sorted records\n", count);
    
    // Cleanup
    free(records);
    return 0;
}
