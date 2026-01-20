#include "hash_table.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 256
#define INITIAL_BUFFER_SIZE 1024

// ============================================================================
// FUNZIONI DI SUPPORTO PER LA HASH TABLE
// ============================================================================

/**
 * @brief Confronta due stringhe.
 * @param a Prima stringa.
 * @param b Seconda stringa.
 * @return Risultato del confronto (come strcmp).
 */
int compare_string(const void* a, const void* b) {
    return strcmp((const char*)a, (const char*)b);
}

/**
 * @brief Calcola l'hash di una stringa usando l'algoritmo djb2.
 * @param k Stringa di cui calcolare l'hash.
 * @return Valore hash.
 */
unsigned long hash_string(const void* k) {
    unsigned long hash = 5381;
    int c;
    const char* str = (const char*)k;
    
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c; // hash * 33 + c
    }
    
    return hash;
}

// ============================================================================
// FUNZIONI DI ELABORAZIONE TESTO
// ============================================================================

/**
 * @brief Normalizza una parola: converte in minuscolo e rimuove punteggiatura.
 * @param word Parola da normalizzare (modificata in place).
 */
void normalize_word(char* word) {
    int i, j = 0;
    
    // Rimuove punteggiatura e converte in minuscolo
    for (i = 0; word[i] != '\0'; i++) {
        if (isalpha((unsigned char)word[i])) {
            word[j++] = tolower((unsigned char)word[i]);
        }
    }
    word[j] = '\0';
}

/**
 * @brief Verifica se un carattere è un delimitatore di parola.
 * @param c Carattere da verificare.
 * @return 1 se è delimitatore, 0 altrimenti.
 */
int is_delimiter(char c) {
    return isspace((unsigned char)c) || 
           ispunct((unsigned char)c) || 
           c == '\0';
}

/**
 * @brief Estrae la prossima parola da una linea di testo.
 * @param line Linea di testo.
 * @param pos Posizione corrente (aggiornata).
 * @param word Buffer per la parola estratta.
 * @return 1 se una parola è stata estratta, 0 se fine linea.
 */
int get_next_word(const char* line, int* pos, char* word) {
    int word_len = 0;
    
    // Salta delimitatori iniziali
    while (line[*pos] != '\0' && is_delimiter(line[*pos])) {
        (*pos)++;
    }
    
    // Fine della linea
    if (line[*pos] == '\0') {
        return 0;
    }
    
    // Estrae la parola
    while (line[*pos] != '\0' && !is_delimiter(line[*pos]) && word_len < MAX_WORD_LENGTH - 1) {
        word[word_len++] = line[*pos];
        (*pos)++;
    }
    
    word[word_len] = '\0';
    return word_len > 0;
}

// ============================================================================
// CONTEGGIO FREQUENZE
// ============================================================================

/**
 * @brief Aggiunge o incrementa il conteggio di una parola nella hash table.
 * @param table Hash table.
 * @param word Parola da contare.
 */
void count_word(HashTable* table, const char* word) {
    // Cerca se la parola esiste già
    int* count = (int*)hash_table_get(table, word);
    
    if (count != NULL) {
        // Parola già presente: incrementa il conteggio
        (*count)++;
    } else {
        // Nuova parola: crea una copia permanente e inizializza conteggio
        char* word_copy = strdup(word);
        if (word_copy == NULL) {
            fprintf(stderr, "Errore: memoria insufficiente\n");
            exit(EXIT_FAILURE);
        }
        
        int* new_count = malloc(sizeof(int));
        if (new_count == NULL) {
            fprintf(stderr, "Errore: memoria insufficiente\n");
            free(word_copy);
            exit(EXIT_FAILURE);
        }
        
        *new_count = 1;
        hash_table_put(table, word_copy, new_count);
    }
}

/**
 * @brief Elabora un file di testo e conta le frequenze delle parole.
 * @param filepath Percorso del file.
 * @param table Hash table per memorizzare le frequenze.
 * @return 0 se successo, -1 se errore.
 */
int process_file(const char* filepath, HashTable* table) {
    FILE* file = fopen(filepath, "r");
    if (file == NULL) {
        fprintf(stderr, "Errore: impossibile aprire il file '%s'\n", filepath);
        return -1;
    }
    
    char* line = NULL;
    size_t line_size = 0;
    ssize_t read;
    char word[MAX_WORD_LENGTH];
    
    // Legge il file riga per riga
    while ((read = getline(&line, &line_size, file)) != -1) {
        int pos = 0;
        
        // Estrae tutte le parole dalla linea
        while (get_next_word(line, &pos, word)) {
            normalize_word(word);
            
            // Ignora parole vuote (solo punteggiatura)
            if (strlen(word) > 0) {
                count_word(table, word);
            }
        }
    }
    
    free(line);
    fclose(file);
    return 0;
}

// ============================================================================
// RICERCA PAROLA PIÙ FREQUENTE
// ============================================================================

/**
 * @brief Struttura per memorizzare il risultato della ricerca.
 */
typedef struct {
    const char* word;
    int count;
} WordFrequency;

/**
 * @brief Trova la parola più frequente con lunghezza minima.
 * @param table Hash table con le frequenze.
 * @param min_length Lunghezza minima della parola.
 * @return Struttura con la parola più frequente e il suo conteggio.
 */
WordFrequency find_most_frequent(HashTable* table, int min_length) {
    WordFrequency result = {NULL, 0};
    
    // Ottiene tutte le chiavi (parole)
    void** keys = hash_table_keyset(table);
    if (keys == NULL) {
        return result;
    }
    
    int size = hash_table_size(table);
    
    // Scorre tutte le parole
    for (int i = 0; i < size; i++) {
        const char* word = (const char*)keys[i];
        int word_len = strlen(word);
        
        // Verifica lunghezza minima
        if (word_len >= min_length) {
            int* count = (int*)hash_table_get(table, word);
            
            if (count != NULL && *count > result.count) {
                result.word = word;
                result.count = *count;
            }
        }
    }
    
    free(keys);
    return result;
}

// ============================================================================
// LIBERAZIONE MEMORIA
// ============================================================================

/**
 * @brief Libera la memoria allocata per chiavi e valori nella hash table.
 * @param table Hash table da pulire.
 */
void cleanup_table(HashTable* table) {
    void** keys = hash_table_keyset(table);
    if (keys == NULL) {
        return;
    }
    
    int size = hash_table_size(table);
    
    for (int i = 0; i < size; i++) {
        char* word = (char*)keys[i];
        int* count = (int*)hash_table_get(table, word);
        
        free(word);   // Libera la stringa
        free(count);  // Libera il contatore
    }
    
    free(keys);
}

// ============================================================================
// MAIN
// ============================================================================

/**
 * @brief Stampa le istruzioni d'uso del programma.
 * @param program_name Nome del programma.
 */
void print_usage(const char* program_name) {
    fprintf(stderr, "Uso: %s <filepath> <min_length>\n", program_name);
    fprintf(stderr, "\n");
    fprintf(stderr, "Argomenti:\n");
    fprintf(stderr, "  filepath    - Percorso del file di testo da analizzare\n");
    fprintf(stderr, "  min_length  - Lunghezza minima delle parole da considerare\n");
    fprintf(stderr, "\n");
    fprintf(stderr, "Esempio:\n");
    fprintf(stderr, "  %s data/iliade.txt 6\n", program_name);
}

int main(int argc, char* argv[]) {
    // Verifica argomenti
    if (argc != 3) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }
    
    const char* filepath = argv[1];
    int min_length = atoi(argv[2]);
    
    if (min_length <= 0) {
        fprintf(stderr, "Errore: min_length deve essere un intero positivo\n");
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }
    
    printf("Analisi del file: %s\n", filepath);
    printf("Lunghezza minima parole: %d\n\n", min_length);
    
    // Crea la hash table
    HashTable* table = hash_table_create(compare_string, hash_string);
    if (table == NULL) {
        fprintf(stderr, "Errore: impossibile creare la hash table\n");
        return EXIT_FAILURE;
    }
    
    // Elabora il file
    printf("Lettura e conteggio parole in corso...\n");
    if (process_file(filepath, table) != 0) {
        hash_table_free(table);
        return EXIT_FAILURE;
    }
    
    // Statistiche
    int total_words = hash_table_size(table);
    printf("Parole uniche trovate: %d\n\n", total_words);
    
    // Trova la parola più frequente
    WordFrequency result = find_most_frequent(table, min_length);
    
    if (result.word != NULL) {
        printf("Parola più frequente (lunghezza >= %d): \"%s\"\n", 
               min_length, result.word);
        printf("Occorrenze: %d\n", result.count);
    } else {
        printf("Nessuna parola trovata con lunghezza >= %d\n", min_length);
    }
    
    // Pulizia memoria
    cleanup_table(table);
    hash_table_free(table);
    
    return EXIT_SUCCESS;
}