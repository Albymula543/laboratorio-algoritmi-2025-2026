/**
 * @file main_ex3.c
 * @brief Task scheduler simulation using Priority Queue.
 * 
 * This program simulates a non-preemptive priority-based task scheduler.
 * Tasks arrive at different times and are executed based on priority.
 * 
 * Usage: ./main_ex3 input.csv output.csv
 * 
 * Input CSV format:
 *   id,start,length,priority
 *   1,0,10,5
 *   2,5,3,8
 *   ...
 * 
 * Output CSV format:
 *   id,exec_start
 *   1,0
 *   2,10
 *   ...
 */

#include "../include/priority_queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ========== Task Structure ========== */

/**
 * @brief Represents a task in the scheduling system.
 */
typedef struct {
    int id;          // Unique identifier
    int start;       // Arrival time
    int length;      // Execution duration
    int priority;    // Priority level (1-10, higher = more important)
    int exec_start;  // Actual start time (computed by scheduler)
} Task;

/* ========== CSV Reading Functions ========== */

/**
 * @brief Reads tasks from CSV file.
 * 
 * Expected format:
 *   id,start,length,priority
 *   1,0,10,5
 *   2,5,3,8
 * 
 * @param filename Path to input CSV file.
 * @param num_tasks Output parameter: number of tasks read.
 * @return Dynamically allocated array of tasks, or NULL on error.
 *         Caller must free the returned array.
 */
Task* read_tasks_csv(const char* filename, int* num_tasks) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Cannot open file '%s'\n", filename);
        return NULL;
    }
    
    // Initial capacity
    int capacity = 10;
    Task* tasks = (Task*)malloc(capacity * sizeof(Task));
    if (!tasks) {
        fprintf(stderr, "Error: Memory allocation failed\n");
        fclose(file);
        return NULL;
    }
    
    char line[256];
    int count = 0;
    int line_num = 0;
    
    // Read file line by line
    while (fgets(line, sizeof(line), file)) {
        line_num++;
        
        // Skip header line
        if (line_num == 1) {
            continue;
        }
        
        // Remove newline if present
        line[strcspn(line, "\n")] = '\0';
        
        // Resize array if needed
        if (count >= capacity) {
            capacity *= 2;
            Task* new_tasks = (Task*)realloc(tasks, capacity * sizeof(Task));
            if (!new_tasks) {
                fprintf(stderr, "Error: Memory reallocation failed\n");
                free(tasks);
                fclose(file);
                return NULL;
            }
            tasks = new_tasks;
        }
        
        // Parse CSV line: id,start,length,priority
        int id, start, length, priority;
        int fields = sscanf(line, "%d,%d,%d,%d", &id, &start, &length, &priority);
        
        if (fields != 4) {
            fprintf(stderr, "Warning: Invalid format at line %d (expected 4 fields, got %d)\n", 
                    line_num, fields);
            continue;  // Skip malformed line
        }
        
        // Validate values
        if (start < 0 || length <= 0 || priority < 1 || priority > 10) {
            fprintf(stderr, "Warning: Invalid values at line %d (start=%d, length=%d, priority=%d)\n",
                    line_num, start, length, priority);
            continue;  // Skip invalid task
        }
        
        // Store task
        tasks[count].id = id;
        tasks[count].start = start;
        tasks[count].length = length;
        tasks[count].priority = priority;
        tasks[count].exec_start = -1;  // Not yet scheduled
        
        count++;
    }
    
    fclose(file);
    
    if (count == 0) {
        fprintf(stderr, "Error: No valid tasks found in file\n");
        free(tasks);
        return NULL;
    }
    
    *num_tasks = count;
    return tasks;
}

/**
 * @brief Writes scheduling results to CSV file.
 * 
 * Output format:
 *   id,exec_start
 *   1,0
 *   2,10
 * 
 * Tasks are written in ascending order by ID.
 * 
 * @param filename Path to output CSV file.
 * @param tasks Array of tasks with computed exec_start.
 * @param num_tasks Number of tasks in the array.
 * @return 1 on success, 0 on error.
 */
int write_results_csv(const char* filename, Task* tasks, int num_tasks) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        fprintf(stderr, "Error: Cannot create output file '%s'\n", filename);
        return 0;
    }
    
    // Write header
    fprintf(file, "id,exec_start\n");
    
    // Sort tasks by ID (simple bubble sort for small datasets)
    for (int i = 0; i < num_tasks - 1; i++) {
        for (int j = 0; j < num_tasks - i - 1; j++) {
            if (tasks[j].id > tasks[j + 1].id) {
                Task temp = tasks[j];
                tasks[j] = tasks[j + 1];
                tasks[j + 1] = temp;
            }
        }
    }
    
    // Write task results
    for (int i = 0; i < num_tasks; i++) {
        fprintf(file, "%d,%d\n", tasks[i].id, tasks[i].exec_start);
    }
    
    fclose(file);
    return 1;
}

/* ========== Argument Parsing ========== */

/**
 * @brief Validates and parses command-line arguments.
 * 
 * @param argc Argument count from main.
 * @param argv Argument vector from main.
 * @param input_file Output: path to input CSV.
 * @param output_file Output: path to output CSV.
 * @return 1 if arguments valid, 0 otherwise.
 */
int parse_arguments(int argc, char* argv[], const char** input_file, const char** output_file) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input.csv> <output.csv>\n", argv[0]);
        fprintf(stderr, "\n");
        fprintf(stderr, "Example:\n");
        fprintf(stderr, "  %s tasks.csv results.csv\n", argv[0]);
        fprintf(stderr, "\n");
        fprintf(stderr, "Input CSV format:\n");
        fprintf(stderr, "  id,start,length,priority\n");
        fprintf(stderr, "  1,0,10,5\n");
        fprintf(stderr, "  2,5,3,8\n");
        return 0;
    }
    
    *input_file = argv[1];
    *output_file = argv[2];
    
    return 1;
}

/* ========== Main Function (Placeholder) ========== */

/**
 * @brief Main entry point.
 * 
 * TODO: Implement scheduler simulation in next commits.
 */
int main(int argc, char* argv[]) {
    // Parse arguments
    const char* input_file;
    const char* output_file;
    
    if (!parse_arguments(argc, argv, &input_file, &output_file)) {
        return 1;
    }
    
    // Read tasks from CSV
    int num_tasks;
    Task* tasks = read_tasks_csv(input_file, &num_tasks);
    
    if (!tasks) {
        return 1;
    }
    
    printf("Successfully read %d tasks from '%s'\n", num_tasks, input_file);
    
    // TODO: Implement scheduler simulation (Commit 15)
    // For now, just set exec_start = start (dummy implementation)
    for (int i = 0; i < num_tasks; i++) {
        tasks[i].exec_start = tasks[i].start;
    }
    
    // Write results
    if (!write_results_csv(output_file, tasks, num_tasks)) {
        free(tasks);
        return 1;
    }
    
    printf("Results written to '%s'\n", output_file);
    
    // Cleanup
    free(tasks);
    
    return 0;
}
