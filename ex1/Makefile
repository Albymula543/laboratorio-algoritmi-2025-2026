# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
INCLUDES = -I include

# Directories
SRC_DIR = src
INC_DIR = include
OBJ_DIR = obj
BIN_DIR = bin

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

# Main executable
MAIN_SRC = $(SRC_DIR)/main_ex1.c
MAIN_OBJ = $(OBJ_DIR)/main_ex1.o
MAIN_BIN = $(BIN_DIR)/main_ex1

# Default target
all: directories $(MAIN_BIN)
	
# Create directories
directories:
	@mkdir -p $(OBJ_DIR)
	@mkdir -p $(BIN_DIR)

# Compile source files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Clean
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

run: $(MAIN_BIN)
		./$(MAIN_BIN) records.bin output.bin 1 50; 
	
.PHONY: all clean directories run
