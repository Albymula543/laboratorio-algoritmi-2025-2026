#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/sort_records.h"

void print_usage(const char *program_name) {
    fprintf(stderr, "Usage: %s <input_file> <output_file> <field> <k>\n", program_name);
    fprintf(stderr, "\n");
    fprintf(stderr, "Parameters:\n");
    fprintf(stderr, "  input_file   : Path to input binary file containing records\n");
    fprintf(stderr, "  output_file  : Path to output binary file for sorted records\n");
    fprintf(stderr, "  field        : Field to sort by (1=id, 2=field1, 3=field2, 4=field3)\n");
    fprintf(stderr, "  k            : Threshold for hybrid sort (0=pure QuickSort)\n");
    fprintf(stderr, "\n");
    fprintf(stderr, "Example:\n");
    fprintf(stderr, "  %s records.bin output.bin 1 50\n", program_name);
    fprintf(stderr, "\n");
}

int main(int argc, char *argv[]) {
    // Check command line arguments
    if (argc != 5) {
        fprintf(stderr, "Error: Invalid number of arguments\n\n");
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }
    
    // Parse arguments
    const char *input_filename = argv[1];
    const char *output_filename = argv[2];
    int field = atoi(argv[3]);
    int k = atoi(argv[4]);
    
    // Validate arguments
    if (field < 1 || field > 4) {
        fprintf(stderr, "Error: field must be between 1 and 4\n\n");
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }
    
    if (k < 0) {
        fprintf(stderr, "Error: k must be non-negative\n\n");
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }
    
    if (strcmp(input_filename, output_filename) == 0) {
        fprintf(stderr, "Error: input and output files must be different\n\n");
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }
    
    // Open input file
    FILE *infile = fopen(input_filename, "rb");
    if (!infile) {
        fprintf(stderr, "Error: Cannot open input file '%s'\n", input_filename);
        perror("fopen");
        return EXIT_FAILURE;
    }
    
    // Open output file
    FILE *outfile = fopen(output_filename, "wb");
    if (!outfile) {
        fprintf(stderr, "Error: Cannot open output file '%s'\n", output_filename);
        perror("fopen");
        fclose(infile);
        return EXIT_FAILURE;
    }
    
    // Print configuration
    printf("==============================================\n");
    printf("HybridSort - Record Sorting Tool\n");
    printf("==============================================\n");
    printf("Input file:  %s\n", input_filename);
    printf("Output file: %s\n", output_filename);
    printf("Sort field:  %d\n", field);
    printf("Threshold k: %d\n", k);
    printf("==============================================\n\n");
    
    // Sort records
    int result = sort_records(infile, outfile, (size_t)field, (size_t)k);
    
    // Close files
    fclose(infile);
    fclose(outfile);
    
    // Check result
    if (result < 0) {
        fprintf(stderr, "\nSorting failed\n");
        return EXIT_FAILURE;
    }
    
    printf("\nSorting completed successfully!\n");
    return EXIT_SUCCESS;
}
