CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2 -g
CFLAGS_TEST = -Wall -Wextra -std=c11 -g  # No -Werror for Unity compatibility

# Directories
SRC_DIR = src
INC_DIR = include
OBJ_DIR = obj
BIN_DIR = bin
LIB_DIR = lib
UNITY_DIR = $(LIB_DIR)/unity

# External dependencies
EX2_DIR = ../ex2
EX2_OBJ = $(EX2_DIR)/obj/hash_table.o

# Include paths
INCLUDES = -I$(INC_DIR) -I$(EX2_DIR)/include -I$(UNITY_DIR)

# Source files
MAIN_SRC = $(SRC_DIR)/main_ex3.c
PQ_SRC = $(SRC_DIR)/priority_queue.c
TEST_SRC = $(SRC_DIR)/test_ex3.c
UNITY_SRC = $(UNITY_DIR)/unity.c

# Object files
MAIN_OBJ = $(OBJ_DIR)/main_ex3.o
PQ_OBJ = $(OBJ_DIR)/priority_queue.o
TEST_OBJ = $(OBJ_DIR)/test_ex3.o
UNITY_OBJ = $(OBJ_DIR)/unity.o

# Executables
MAIN_EXEC = $(BIN_DIR)/main_ex3
TEST_EXEC = $(BIN_DIR)/test_ex3

# Data files
SAMPLE_INPUT = data/test_tasks.csv
SAMPLE_OUTPUT = data/output.csv

# ==============================================================================
# Targets
# ==============================================================================

.PHONY: all clean test run help

# Default target
all: $(MAIN_EXEC) $(TEST_EXEC)

# Main executable
$(MAIN_EXEC): $(MAIN_OBJ) $(PQ_OBJ) $(EX2_OBJ) | $(BIN_DIR)
	@echo "Linking main_ex3..."
	$(CC) $(CFLAGS) -o $@ $(MAIN_OBJ) $(PQ_OBJ) $(EX2_OBJ)
	@echo "✓ Built: $@"

# Test executable
$(TEST_EXEC): $(TEST_OBJ) $(PQ_OBJ) $(UNITY_OBJ) $(EX2_OBJ) | $(BIN_DIR)
	@echo "Linking test_ex3..."
	$(CC) $(CFLAGS_TEST) -o $@ $(TEST_OBJ) $(PQ_OBJ) $(UNITY_OBJ) $(EX2_OBJ)
	@echo "✓ Built: $@"

# Object files compilation
$(OBJ_DIR)/main_ex3.o: $(MAIN_SRC) $(INC_DIR)/priority_queue.h | $(OBJ_DIR)
	@echo "Compiling main_ex3.c..."
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(OBJ_DIR)/priority_queue.o: $(PQ_SRC) $(INC_DIR)/priority_queue.h $(INC_DIR)/hash_table.h | $(OBJ_DIR)
	@echo "Compiling priority_queue.c..."
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(OBJ_DIR)/test_ex3.o: $(TEST_SRC) $(INC_DIR)/priority_queue.h | $(OBJ_DIR)
	@echo "Compiling test_ex3.c..."
	$(CC) $(CFLAGS_TEST) $(INCLUDES) -c $< -o $@

$(OBJ_DIR)/unity.o: $(UNITY_SRC) | $(OBJ_DIR)
	@echo "Compiling Unity framework..."
	$(CC) $(CFLAGS_TEST) -I$(UNITY_DIR) -c $< -o $@

# Create directories if they don't exist
$(BIN_DIR):
	@mkdir -p $(BIN_DIR)

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

# ==============================================================================
# Utility Targets
# ==============================================================================

# Build and run tests
test: $(TEST_EXEC)
	@echo ""
	@echo "=========================================="
	@echo "Running Unit Tests"
	@echo "=========================================="
	@./$(TEST_EXEC)

# Build and run main with sample data
run: $(MAIN_EXEC)
	@echo ""
	@echo "=========================================="
	@echo "Running Task Scheduler with Sample Data"
	@echo "=========================================="
	@./$(MAIN_EXEC) $(SAMPLE_INPUT) $(SAMPLE_OUTPUT)
	@echo ""
	@echo "Output written to: $(SAMPLE_OUTPUT)"
	@cat $(SAMPLE_OUTPUT)

# Clean generated files
clean:
	@echo "Cleaning generated files..."
	@rm -rf $(OBJ_DIR) $(BIN_DIR)
	@rm -f $(SAMPLE_OUTPUT)
	@echo "✓ Clean complete"

# Display help
help:
	@echo "Exercise 3 - Priority Queue Task Scheduler"
	@echo ""
	@echo "Available targets:"
	@echo "  make all       - Build both executables (default)"
	@echo "  make main_ex3  - Build task scheduler"
	@echo "  make test_ex3  - Build unit tests"
	@echo "  make test      - Build and run unit tests"
	@echo "  make run       - Build and run with sample data"
	@echo "  make clean     - Remove all generated files"
	@echo "  make help      - Show this help message"
	@echo ""
	@echo "Requirements:"
	@echo "  - Exercise 2 hash_table.o at: $(EX2_OBJ)"
	@echo "  - Unity framework at: $(UNITY_DIR)/"
	@echo ""
	@echo "Example usage:"
	@echo "  make clean && make all"
	@echo "  make test"
	@echo "  make run"
	@echo "  ./bin/main_ex3 input.csv output.csv"

# ==============================================================================
# Dependency Checking
# ==============================================================================

# Check if Exercise 2 hash_table.o exists
$(EX2_OBJ):
	@echo "ERROR: Exercise 2 hash_table.o not found at: $@"
	@echo "Please compile Exercise 2 first:"
	@echo "  cd ../ex2 && make"
	@exit 1