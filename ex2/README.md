# Esercizio 2 - Tavola Hash con Concatenamento

## 📋 Descrizione

Implementazione di una **hash table generica con concatenamento** (chaining) per gestire coppie chiave-valore di tipi arbitrari. Include un programma principale che utilizza la struttura dati per trovare la parola più frequente in un file di testo.

## 🏗️ Struttura del Progetto

```
ex2/
├── src/
│   ├── hash_table.h          # Interfaccia pubblica hash table
│   ├── hash_table.c          # Implementazione hash table
│   ├── main_ex2.c            # Programma principale
│   └── test_ex2.c            # Unit test
├── lib/
│   └── unity/                # Framework di testing Unity
│       ├── unity.h
│       ├── unity.c
│       └── unity_internals.h
├── bin/                      # Eseguibili (generati da make)
│   ├── main_ex2
│   └── test_ex2
├── obj/                      # File oggetto (generati da make)
├── Makefile                  # Build system
├── .gitignore               # File da escludere da Git
└── README.md                # Questo file
```

## 🔧 Implementazione

### Hash Table con Concatenamento

#### Caratteristiche Principali
- **Gestione collisioni**: Liste concatenate (chaining)
- **Resize dinamico**: Raddoppia capacità quando load factor ≥ 0.75
- **Capacità iniziale**: 16 bucket
- **Funzione hash**: djb2 (hash * 33 + c)
- **Tipo generico**: Supporto chiavi e valori di tipi arbitrari tramite `void*`

#### Struttura Dati

```c
typedef struct Node {
    void* key;
    void* value;
    struct Node* next;
} Node;

typedef struct HashTable {
    Node** buckets;           // Array di liste concatenate
    size_t capacity;          // Numero di bucket
    size_t size;              // Numero di elementi
    CompareFunction compare;  // Funzione confronto chiavi
    HashFunction hash;        // Funzione hash
} HashTable;
```

#### API Fornita

| Funzione | Complessità | Descrizione |
|----------|-------------|-------------|
| `hash_table_create()` | O(1) | Crea una nuova hash table |
| `hash_table_put()` | O(1)* | Inserisce o aggiorna coppia chiave-valore |
| `hash_table_get()` | O(1)* | Recupera valore associato a chiave |
| `hash_table_contains_key()` | O(1)* | Verifica presenza chiave |
| `hash_table_remove()` | O(1)* | Rimuove chiave e valore |
| `hash_table_size()` | O(1) | Ritorna numero elementi |
| `hash_table_keyset()` | O(n) | Ritorna array di tutte le chiavi |
| `hash_table_free()` | O(n) | Libera memoria |

\* *Complessità media con buona distribuzione hash*

### Programma Principale (main_ex2)

#### Funzionalità
Analizza un file di testo e trova la **parola più frequente** con lunghezza minima specificata.

#### Algoritmo
1. **Lettura file**: Carattere per carattere con `fgetc()`
2. **Normalizzazione**: 
   - Conversione in lowercase
   - Rimozione punteggiatura con `isalnum()`
3. **Conteggio frequenze**: Uso hash table (chiave=parola, valore=conteggio)
4. **Ricerca massimo**: Scansione di tutte le chiavi con `hash_table_keyset()`

#### Gestione Memoria
- **Parole duplicate**: Liberate immediatamente per evitare memory leak
- **Parole nuove**: Allocate dinamicamente con `malloc()`
- **Cleanup finale**: Libera tutte le chiavi, valori e hash table

## 🚀 Compilazione

### Comandi Make

```bash
# Compila tutto (main e test)
make all

# Compila solo il programma principale
make main

# Compila solo i test
make test

# Esegue i test unitari
make run-test

# Pulizia file compilati
make clean

# Mostra aiuto
make help
```

## 📊 Utilizzo

### Programma Principale

#### Sintassi
```bash
./bin/main_ex2 <filepath> <min_length>
```

#### Parametri
- `filepath`: Percorso del file di testo da analizzare
- `min_length`: Lunghezza minima delle parole da considerare (≥ 0)

#### Esempi

```bash
# Trova parola più frequente con lunghezza ≥ 6 nel file Iliade
./bin/main_ex2 data/iliade.txt 6
# Output: Most frequent word (>= 6 chars): 'achilles' (247 times)

# Considera tutte le parole (min_length=0)
./bin/main_ex2 data/iliade.txt 0
# Output: Most frequent word (>= 0 chars): 'the' (5234 times)

# Parole lunghe (≥ 10 caratteri)
./bin/main_ex2 data/iliade.txt 10
# Output: Most frequent word (>= 10 chars): 'providence' (12 times)
```


### Test Unitari

```bash
# Esegui tutti i test
./bin/test_ex2

# Output atteso:
# ....................................
# OK (44 Tests 0 Failures 0 Ignored)
```

#### Copertura Test
I 44 test coprono:
- ✅ Creazione e distruzione hash table
- ✅ Inserimento e recupero valori
- ✅ Aggiornamento valori esistenti
- ✅ Rimozione elementi
- ✅ Gestione collisioni
- ✅ Resize dinamico
- ✅ Operazioni su chiavi di tipo stringa e intero
- ✅ Casi limite (hash table vuota, chiavi inesistenti)
- ✅ Stress test con molti elementi

## 🧪 Testing e Validazione

### Test con File Iliade

```bash
# Scarica il file di test
mkdir -p data
wget -O data/iliade.txt "https://datacloud.di.unito.it/index.php/s/Ti4Mz7j4Xtjn3Db/download"

# Test principale (come correttore Moodle)
./bin/main_ex2 data/iliade.txt 6

# Verifica performance
time ./bin/main_ex2 data/iliade.txt 6
# Tempo atteso: < 1 secondo
```

### Test Memory Leak (Valgrind)

```bash
# Verifica assenza memory leak
valgrind --leak-check=full --show-leak-kinds=all ./bin/main_ex2 data/iliade.txt 6

# Output atteso:
# All heap blocks were freed -- no leaks are possible
# ERROR SUMMARY: 0 errors from 0 contexts
```


## 🤖 Processo di Sviluppo con Large Language Model

### Approccio Utilizzato

Questo esercizio è stato sviluppato con il supporto di un **Large Language Model** (ChatGPT/Perplexity AI) secondo le linee guida del corso.

### Iterazioni Principali

#### 1. Prompt Iniziale
```
Implementa una hash table generica in C con:
- Concatenamento per gestire collisioni
- Supporto per tipi generici (void*)
- Funzioni: create, put, get, contains_key, remove, size, keyset, free
- Resize dinamico quando load factor > 0.75
```

**Output LLM**: Prima implementazione con struttura base e funzioni principali.

#### 2. Problemi Identificati
- ❌ **Mancava resize dinamico**: Prestazioni degradate su file grandi
- ❌ **Tipo `int` per capacity**: Overflow potenziale con molti elementi
- ❌ **Memory leak**: Parole duplicate non liberate

#### 3. Raffinamenti Successivi

**Iterazione 2**: Aggiunta funzione `resize()`
```
Aggiungi resize dinamico che:
- Raddoppia capacità quando load_factor >= 0.75
- Ridistribuisce elementi nei nuovi bucket
- Mantiene complessità O(1) ammortizzata per put()
```

**Iterazione 3**: Correzione tipi
```
Usa size_t invece di int per:
- capacity (numero bucket)
- size (numero elementi)
- indici array
```

**Iterazione 4**: Gestione memoria nel main
```
Nel programma principale, quando una parola già esiste:
1. Incrementa il contatore
2. Libera immediatamente la parola duplicata con free()
```

**Iterazione 5**: Lettura carattere per carattere
```
Sostituisci getline() + tokenizzazione con:
- fgetc() per lettura carattere per carattere
- isalnum() per identificare caratteri validi
- tolower() immediato durante lettura
```

### Sfide Incontrate

#### 1. Complessità Computazionale
**Problema**: Prima implementazione senza resize aveva O(n) per operazioni su hash table grande.

**Soluzione**: Implementato resize dinamico con load factor 0.75 per mantenere O(1) ammortizzato.

#### 2. Gestione Punteggiatura
**Problema**: `fscanf()` non rimuoveva punteggiatura attaccata alle parole ("Achilles," → "achilles,").

**Soluzione**: Lettura carattere per carattere con `isalnum()` filtra solo caratteri alfanumerici.

#### 3. Memory Leak
**Problema**: Valgrind segnalava leak di stringhe duplicate.

**Soluzione**: Liberare `word` quando `hash_table_get()` trova chiave esistente.

#### 4. Formato Output
**Problema**: Test Moodle richiedevano formato esatto con apici singoli.

**Soluzione**: Cambiato da `"parola"` a `'parola'` e da due righe a una sola.

### Considerazioni Generali

#### Vantaggi Uso LLM
- ✅ Accelerazione sviluppo struttura base
- ✅ Generazione automatica test unitari completi
- ✅ Suggerimenti su corner case da testare

#### Limiti Riscontrati
- ⚠️ LLM non sempre rispetta vincoli di complessità
- ⚠️ Codice generato necessita revisione critica
- ⚠️ Formattazione output non sempre conforme alle specifiche

#### Lezioni Apprese
- **Supervisione critica necessaria**: Verificare complessità e correttezza algoritmica
- **Testing essenziale**: Validare output con file reali (iliade.txt)
- **Iterazione richiesta**: Raffinamento progressivo tramite prompt specifici

## 📝 Note Implementative

### Scelte Progettuali

#### 1. Funzione Hash djb2
```c
unsigned long hash_string(const void* a) {
    unsigned long hash = 5381;
    int c;
    const char* str = (const char*)a;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c;  // hash * 33 + c
    return hash;
}
```
**Motivazione**: Ottima distribuzione, semplice, veloce, ampiamente testata.

#### 2. Load Factor 0.75
**Motivazione**: Bilanciamento tra memoria usata e prestazioni:
- Load factor < 0.75: Spreco memoria
- Load factor > 0.75: Troppe collisioni, prestazioni degradate

#### 3. Lettura Carattere per Carattere
**Motivazione**: Controllo completo su normalizzazione e parsing, evita problemi con `strtok()` o `fscanf()`.

### Gestione Errori

```c
// Controlli NULL su tutti i parametri
if (!table) return;

// Controlli allocazione memoria
if (!new_node) return;

// Controlli apertura file
if (!file) {
    perror("Error opening file");
    return EXIT_FAILURE;
}
```

## 🐛 Troubleshooting

### Problema: Compilazione fallita
```bash
# Verifica GCC installato
gcc --version

# Verifica percorsi file
ls -R src/ lib/

# Ricompila da zero
make clean && make all
```

### Problema: Test falliti
```bash
# Esegui test con verbose
./bin/test_ex2 -v

# Verifica Unity framework
ls lib/unity/
```

### Problema: Tempo esecuzione > 5 secondi
```bash
# Verifica resize funziona
# Aggiungi printf in resize() per debug

# Testa con file piccolo
head -1000 data/iliade.txt > test_small.txt
time ./bin/main_ex2 test_small.txt 6
```

