# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g -O2
INCLUDES = -I include -I lib/unity

# Directories
SRC_DIR = src
INC_DIR = include
OBJ_DIR = obj
BIN_DIR = bin
LIB_DIR = lib/unity

# Source files (solo quelli che hai finora)
SOURCES = $(SRC_DIR)/utils.c \
          $(SRC_DIR)/selectionsort.c \
          $(SRC_DIR)/quicksort.c \
          $(SRC_DIR)/hybridsort.c \
		  $(SRC_DIR)/comparators.c \	
		  $(SRC_DIR)/record_io.c \
		  $(SRC_DIR)/sort_records.c

# Object files
OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SOURCES))

# Unity framework
UNITY_SRC = $(LIB_DIR)/unity.c
UNITY_OBJ = $(OBJ_DIR)/unity.o

# Main executable
MAIN_SRC = $(SRC_DIR)/main_ex1.c
MAIN_OBJ = $(OBJ_DIR)/main_ex1.o
MAIN_BIN = $(BIN_DIR)/main_ex1

# Test executable
TEST_SRC = $(SRC_DIR)/test_ex1.c
TEST_OBJ = $(OBJ_DIR)/test_ex1.o
TEST_BIN = $(BIN_DIR)/test_ex1

# Default target
all: directories $(MAIN_BIN) $(TEST_BIN)
	
# Create directories
directories:
	@mkdir -p $(OBJ_DIR)
	@mkdir -p $(BIN_DIR)


# Build main executable
$(MAIN_BIN): $(OBJECTS) $(MAIN_OBJ)
	$(CC) $(CFLAGS) -o $@ $^ -lm

# Build test executable
$(TEST_BIN): $(OBJECTS) $(TEST_OBJ) $(UNITY_OBJ)
	$(CC) $(CFLAGS) -o $@ $^ -lm

# Compile source files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Compile Unity framework
$(UNITY_OBJ): $(UNITY_SRC)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@


# Clean
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

run: $(MAIN_BIN)
		./$(MAIN_BIN) records.bin output.bin 1 50; 
	
.PHONY: all clean directories test run
