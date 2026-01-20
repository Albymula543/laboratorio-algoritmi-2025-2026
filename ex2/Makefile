# Makefile per Esercizio 2 - Hash Table

# Compiler e flags
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2 -g

# Directory
SRCDIR = src
OBJDIR = obj
BINDIR = bin
UNITYDIR = lib/unity

# File sorgenti
HASH_TABLE_SRC = $(SRCDIR)/hash_table.c
MAIN_SRC = $(SRCDIR)/main_ex2.c
TEST_SRC = $(SRCDIR)/test_ex2.c

# Unity framework
UNITY_SRC = $(UNITYDIR)/unity.c

# File oggetto
HASH_TABLE_OBJ = $(OBJDIR)/hash_table.o
UNITY_OBJ = $(OBJDIR)/unity.o

# Eseguibili
MAIN_EXEC = $(BINDIR)/main_ex2
TEST_EXEC = $(BINDIR)/test_ex2

# Include paths
INCLUDES = -I$(SRCDIR) -I$(UNITYDIR)

# ============================================================================
# TARGET PRINCIPALI
# ============================================================================

# Target di default: compila tutto
all: $(MAIN_EXEC) $(TEST_EXEC)

# Target per compilare solo i test
test: $(TEST_EXEC)

# Target per compilare solo il main
main: $(MAIN_EXEC)

# ============================================================================
# COMPILAZIONE ESEGUIBILI
# ============================================================================

# Compila main_ex2
$(MAIN_EXEC): $(MAIN_SRC) $(HASH_TABLE_OBJ) | $(BINDIR)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $(MAIN_SRC) $(HASH_TABLE_OBJ)
	@echo "✓ main_ex2 compilato con successo"

# Compila test_ex2
$(TEST_EXEC): $(TEST_SRC) $(HASH_TABLE_OBJ) $(UNITY_OBJ) | $(BINDIR)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $(TEST_SRC) $(HASH_TABLE_OBJ) $(UNITY_OBJ)
	@echo "✓ test_ex2 compilato con successo"

# ============================================================================
# COMPILAZIONE FILE OGGETTO
# ============================================================================

# Compila hash_table.o
$(HASH_TABLE_OBJ): $(HASH_TABLE_SRC) $(SRCDIR)/hash_table.h | $(OBJDIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Compila unity.o
$(UNITY_OBJ): $(UNITY_SRC) $(UNITYDIR)/unity.h $(UNITYDIR)/unity_internals.h | $(OBJDIR)
	$(CC) $(CFLAGS) -I$(UNITYDIR) -c $< -o $@

# ============================================================================
# CREAZIONE DIRECTORY
# ============================================================================

$(BINDIR):
	mkdir -p $(BINDIR)

$(OBJDIR):
	mkdir -p $(OBJDIR)

# ============================================================================
# ESECUZIONE
# ============================================================================

# Esegue i test
run-test: $(TEST_EXEC)
	@echo "=========================================="
	@echo "Esecuzione test suite..."
	@echo "=========================================="
	@./$(TEST_EXEC)

# Esegue il programma principale (esempio)
run-main: $(MAIN_EXEC)
	@echo "=========================================="
	@echo "Esempio esecuzione main_ex2"
	@echo "=========================================="
	@echo "Uso: ./$(MAIN_EXEC) <filepath> <min_length>"
	@echo ""
	@echo "Esempio:"
	@echo "  ./$(MAIN_EXEC) data/iliade.txt 6"

# ============================================================================
# PULIZIA
# ============================================================================

# Rimuove file oggetto e eseguibili
clean:
	rm -rf $(OBJDIR) $(BINDIR)
	@echo "✓ Pulizia completata"

# Pulizia totale (include anche file di backup)
distclean: clean
	rm -f *~ $(SRCDIR)/*~ $(UNITYDIR)/*~
	@echo "✓ Pulizia totale completata"

# ============================================================================
# VALGRIND (per memory leak check)
# ============================================================================

# Esegue i test con Valgrind
valgrind-test: $(TEST_EXEC)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(TEST_EXEC)

# Esegue il main con Valgrind (richiede file di input)
valgrind-main: $(MAIN_EXEC)
	@echo "Uso: valgrind --leak-check=full ./$(MAIN_EXEC) <filepath> <min_length>"

# ============================================================================
# HELP
# ============================================================================

help:
	@echo "Makefile per Esercizio 2 - Hash Table"
	@echo ""
	@echo "Target disponibili:"
	@echo "  make all          - Compila main_ex2 e test_ex2 (default)"
	@echo "  make main         - Compila solo main_ex2"
	@echo "  make test         - Compila solo test_ex2"
	@echo "  make run-test     - Compila ed esegue i test"
	@echo "  make run-main     - Mostra esempio di esecuzione main"
	@echo "  make clean        - Rimuove file oggetto e eseguibili"
	@echo "  make distclean    - Pulizia totale"
	@echo "  make valgrind-test - Esegue test con Valgrind"
	@echo "  make valgrind-main - Mostra comando Valgrind per main"
	@echo "  make help         - Mostra questo messaggio"
	@echo ""
	@echo "Esempi:"
	@echo "  make && make run-test"
	@echo "  make main && ./bin/main_ex2 data/iliade.txt 6"

# ============================================================================
# PHONY TARGETS
# ============================================================================

.PHONY: all test main run-test run-main clean distclean valgrind-test valgrind-main help
