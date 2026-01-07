# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
INCLUDES = -I include

# Directories
SRC_DIR = src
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

# Default target
all: directories $(OBJECTS)
	@echo "✅ Compilazione completata con successo!"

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

.PHONY: all clean directories
