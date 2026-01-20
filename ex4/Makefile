# Compilatore e flag
CC = gcc
CFLAGS = -Wall -Wextra -g -O2

# Directory
EX2_DIR = ../ex2
EX2_SRC = $(EX2_DIR)/src/hash_table.c
EX2_OBJ = $(OBJ_DIR)/hash_table.o

INCLUDES = -Iinclude -I$(EX2_DIR)/include

BIN_DIR = bin
OBJ_DIR = obj
SRC_DIR = src

# Target eseguibili
MAIN_TARGET = $(BIN_DIR)/main_ex4
TEST_TARGET = $(BIN_DIR)/test_ex4

# File sorgente
COMMON_SRCS = $(SRC_DIR)/graph.c $(SRC_DIR)/bfs.c
COMMON_OBJS = $(COMMON_SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

MAIN_SRCS = $(SRC_DIR)/main_ex4.c
MAIN_OBJS = $(MAIN_SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

TEST_SRCS = $(SRC_DIR)/test_ex4.c
TEST_OBJS = $(TEST_SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# Target principale
all: directories $(MAIN_TARGET) $(TEST_TARGET)

# Crea le directory necessarie
directories:
	@mkdir -p $(BIN_DIR) $(OBJ_DIR)

# Link del programma principale
$(MAIN_TARGET): $(MAIN_OBJS) $(COMMON_OBJS) $(EX2_OBJ)
	$(CC) $(CFLAGS) $^ -o $@
	@echo "✓ Compilato: $(MAIN_TARGET)"

# Link del programma di test
$(TEST_TARGET): $(TEST_OBJS) $(COMMON_OBJS) $(EX2_OBJ)
	$(CC) $(CFLAGS) $^ -o $@
	@echo "✓ Compilato: $(TEST_TARGET)"

# Compilazione file oggetto da src/
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | directories
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Compilazione hash_table.o dall'esercizio 2
$(EX2_OBJ): $(EX2_SRC) | directories
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Pulizia file generati
clean:
	rm -rf $(BIN_DIR) $(OBJ_DIR)
	@echo "✓ Pulizia completata"

# Esegui i test
test: $(TEST_TARGET)
	@echo "=== Esecuzione test suite ==="
	@./$(TEST_TARGET)

# Esegui il programma principale (esempio)
run: $(MAIN_TARGET)
	@echo "=== Esecuzione programma principale ==="
	@echo "Uso: ./$(MAIN_TARGET) <csv_file> <start_city> <output_file>"
	@echo "Esempio: ./$(MAIN_TARGET) italian_dist_graph.csv Torino output.txt"

# Mostra informazioni sul progetto
info:
	@echo "=== Informazioni Esercizio 4 ==="
	@echo "Sorgenti comuni: $(COMMON_SRCS)"
	@echo "Sorgente main: $(MAIN_SRCS)"
	@echo "Sorgente test: $(TEST_SRCS)"
	@echo "Dipendenza esterna: $(EX2_SRC)"
	@echo ""
	@echo "Target disponibili:"
	@echo "  make all     - Compila tutto"
	@echo "  make clean   - Pulisce i file generati"
	@echo "  make test    - Esegue i test"
	@echo "  make run     - Mostra come eseguire il programma"
	@echo "  make info    - Mostra queste informazioni"

# Dichiarazione target phony
.PHONY: all clean test run info directories
