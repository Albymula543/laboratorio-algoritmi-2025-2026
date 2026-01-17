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

/* ========== Task Comparison and Hash Functions ========== */

/**
 * @brief Compares two tasks for priority queue ordering.
 * 
 * Priority rules (in order):
 * 1. Higher priority value → higher scheduling priority
 * 2. If priority equal, earlier start time → higher scheduling priority
 * 3. If priority and start equal, lower ID → higher scheduling priority
 * 
 * This implements a max-heap where the "maximum" task is:
 * - Highest priority field
 * - Or earliest start time (if priority equal)
 * - Or lowest ID (if priority and start equal)
 * 
 * @param a Pointer to first Task.
 * @param b Pointer to second Task.
 * @return Positive if a has higher scheduling priority than b,
 *         Negative if b has higher scheduling priority than a,
 *         Zero if equal (should not happen with unique IDs).
 * 
 * Examples:
 *   Task(priority=8, start=5, id=1) > Task(priority=5, start=3, id=2)
 *   Task(priority=8, start=3, id=1) > Task(priority=8, start=5, id=2)
 *   Task(priority=8, start=5, id=1) > Task(priority=8, start=5, id=2)
 */
int compare_task(const void* a, const void* b) {
    const Task* t1 = (const Task*)a;
    const Task* t2 = (const Task*)b;
    
    // Rule 1: Compare priority (higher is better)
    if (t1->priority != t2->priority) {
        return t1->priority - t2->priority;
    }
    
    // Rule 2: If priority equal, compare start time (earlier is better)
    // Note: We return t2 - t1 (inverted) because earlier start = higher priority
    if (t1->start != t2->start) {
        return t2->start - t1->start;
    }
    
    // Rule 3: If priority and start equal, compare ID (lower is better)
    // Note: We return t2 - t1 (inverted) because lower ID = higher priority
    return t2->id - t1->id;
}

/**
 * @brief Hash function for Task objects.
 * 
 * Uses the task ID as the hash value, since IDs are unique.
 * This is simple, fast, and provides good distribution for typical workloads.
 * 
 * @param key Pointer to Task.
 * @return Hash value (task ID cast to unsigned long).
 */
unsigned long hash_task(const void* key) {
    const Task* task = (const Task*)key;
    return (unsigned long)(task->id);
}

/* ========== Test Functions for Comparator ========== */

/**
 * @brief Tests the compare_task function with various scenarios.
 * 
 * This function verifies the correctness of the priority rules.
 * Should be called before running the scheduler.
 * 
 * @return 1 if all tests pass, 0 otherwise.
 */
int test_compare_task(void) {
    printf("Testing compare_task function...\n");
    int passed = 1;
    
    // Test 1: Different priorities
    Task t1 = {1, 0, 10, 8, -1};
    Task t2 = {2, 0, 10, 5, -1};
    if (compare_task(&t1, &t2) <= 0) {
        printf("  FAIL: Task with priority 8 should beat priority 5\n");
        passed = 0;
    } else {
        printf("  PASS: Priority comparison (8 > 5)\n");
    }
    
    // Test 2: Same priority, different start times
    Task t3 = {3, 3, 10, 8, -1};
    Task t4 = {4, 10, 10, 8, -1};
    if (compare_task(&t3, &t4) <= 0) {
        printf("  FAIL: Task starting at 3 should beat task starting at 10\n");
        passed = 0;
    } else {
        printf("  PASS: Start time comparison (3 < 10)\n");
    }
    
    // Test 3: Same priority and start, different IDs
    Task t5 = {5, 5, 10, 8, -1};
    Task t6 = {6, 5, 10, 8, -1};
    if (compare_task(&t5, &t6) <= 0) {
        printf("  FAIL: Task with ID 5 should beat task with ID 6\n");
        passed = 0;
    } else {
        printf("  PASS: ID comparison (5 < 6)\n");
    }
    
    // Test 4: Reverse comparison symmetry
    if (compare_task(&t1, &t2) != -compare_task(&t2, &t1)) {
        printf("  FAIL: Comparison should be symmetric\n");
        passed = 0;
    } else {
        printf("  PASS: Comparison symmetry\n");
    }
    
    // Test 5: Complex scenario
    Task t7 = {7, 5, 10, 9, -1};   // Highest priority
    Task t8 = {8, 3, 10, 8, -1};   // Second (earlier start)
    Task t9 = {9, 5, 10, 8, -1};   // Third (same as t8 but later start)
    
    if (compare_task(&t7, &t8) <= 0 || compare_task(&t7, &t9) <= 0) {
        printf("  FAIL: Highest priority task should win\n");
        passed = 0;
    } else if (compare_task(&t8, &t9) <= 0) {
        printf("  FAIL: Earlier start should win when priority equal\n");
        passed = 0;
    } else {
        printf("  PASS: Complex priority scenario\n");
    }
    
    if (passed) {
        printf("All compare_task tests PASSED!\n\n");
    } else {
        printf("Some compare_task tests FAILED!\n\n");
    }
    
    return passed;
}

/**
 * @brief Tests the hash_task function.
 * 
 * @return 1 if tests pass, 0 otherwise.
 */
int test_hash_task(void) {
    printf("Testing hash_task function...\n");
    int passed = 1;
    
    Task t1 = {42, 0, 10, 5, -1};
    Task t2 = {99, 5, 15, 8, -1};
    Task t3 = {42, 10, 20, 3, -1};  // Same ID as t1
    
    unsigned long h1 = hash_task(&t1);
    unsigned long h2 = hash_task(&t2);
    unsigned long h3 = hash_task(&t3);
    
    // Test 1: Hash should equal ID
    if (h1 != 42) {
        printf("  FAIL: Hash of task ID 42 should be 42, got %lu\n", h1);
        passed = 0;
    } else {
        printf("  PASS: Hash equals ID (42)\n");
    }
    
    // Test 2: Different IDs should give different hashes
    if (h1 == h2) {
        printf("  FAIL: Different IDs should give different hashes\n");
        passed = 0;
    } else {
        printf("  PASS: Different IDs → different hashes\n");
    }
    
    // Test 3: Same ID should give same hash (deterministic)
    if (h1 != h3) {
        printf("  FAIL: Same ID should give same hash\n");
        passed = 0;
    } else {
        printf("  PASS: Same ID → same hash (deterministic)\n");
    }
    
    if (passed) {
        printf("All hash_task tests PASSED!\n\n");
    } else {
        printf("Some hash_task tests FAILED!\n\n");
    }
    
    return passed;
}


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
    // Run self-tests on comparator and hash functions
    if (!test_compare_task() || !test_hash_task()) {
        fprintf(stderr, "ERROR: Self-tests failed. Aborting.\n");
        return 1;
    }
    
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

