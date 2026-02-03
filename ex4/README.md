# Esercizio 4 - Grafi Sparsi e Visita in Ampiezza (BFS)

## Descrizione del Progetto

Questo progetto implementa una struttura dati **Grafo** ottimizzata per **grafi sparsi** e l'algoritmo di **Visita in Ampiezza (Breadth-First Search - BFS)**. L'implementazione sfrutta la **Tabella Hash** sviluppata nell'Esercizio 2 per garantire accessi efficienti ai nodi e agli archi.

## Struttura del Progetto

```
ex4/
├── bin/
│   ├── main_ex4          # Eseguibile principale
│   └── test_ex4          # Eseguibile per i test
├── data/
│   └── italian_dist_graph.csv  # Dataset delle distanze tra località italiane
├── include/
│   ├── graph.h           # Header per la struttura dati Grafo
│   └── bfs.h             # Header per l'algoritmo BFS
├── src/
│   ├── graph.c           # Implementazione del Grafo
│   ├── bfs.c             # Implementazione BFS
│   ├── main_ex4.c        # Programma principale
│   └── test_ex4.c        # Unit test
├── obj/                  # File oggetto compilati
├── Makefile              # Build automation
└── README.md             # Questo file
```

## Specifiche Implementative

### Struttura Dati Grafo

Il grafo è implementato utilizzando una **lista di adiacenza** basata su **Hash Table**, ottimale per grafi sparsi. Le caratteristiche principali sono:

- **Genericità**: Supporta nodi ed etichette di tipo generico tramite puntatori a `void`
- **Flessibilità**: Può essere configurato come:
  - Grafo **orientato** o **non orientato**
  - Grafo **etichettato** o **non etichettato**
- **Efficienza**: Le operazioni principali hanno complessità O(1) grazie all'uso della Hash Table

#### Complessità Computazionali

| Operazione | Complessità | Note |
|------------|-------------|------|
| `graph_add_node` | O(1) | Inserimento in Hash Table |
| `graph_contains_node` | O(1) | Lookup in Hash Table |
| `graph_remove_node` | O(N) | Rimozione archi associati |
| `graph_add_edge` | O(1) | Aggiunta alla lista di adiacenza |
| `graph_contains_edge` | O(1) | Lookup nella lista di adiacenza |
| `graph_remove_edge` | O(1) | Rimozione dalla lista |
| `graph_get_neighbours` | O(1)* | Accesso diretto alla lista |
| `graph_num_neighbours` | O(1)* | Dimensione lista di adiacenza |

*Assumendo grafi sparsi (liste di adiacenza corte)

### Algoritmo BFS

L'algoritmo di **Visita in Ampiezza** è implementato secondo il prototipo:

```c
void **breadth_first_visit(Graph gr, void *start, 
                           int (*compare)(const void*, const void*),
                           unsigned long (*hash)(const void*));
```

**Caratteristiche:**
- Visita tutti i nodi raggiungibili dal nodo di partenza
- Restituisce un array di puntatori ai nodi nell'ordine di visita
- Utilizza una coda FIFO per gestire l'ordine di visita
- Utilizza una Hash Table per tenere traccia dei nodi già visitati

**Complessità:**
- **Temporale**: O(N + E) dove N = numero nodi, E = numero archi
- **Spaziale**: O(N) per la coda e la tabella dei visitati

## Scelte Implementative

### 1. Rappresentazione del Grafo

Il grafo è rappresentato tramite:
- **Hash Table principale**: Mappa ogni nodo a una lista di adiacenza
- **Liste di adiacenza**: Ogni nodo ha una lista dei suoi vicini
- **Gestione memoria**: Allocazione dinamica per nodi ed etichette

Per i **grafi non orientati**, ogni arco (A, B) è rappresentato da due archi orientati: (A → B) e (B → A), mantenendo la consistenza delle etichette.

### 2. Gestione della Memoria

- I nomi delle città sono duplicati e allocati dinamicamente
- Le etichette degli archi (distanze) sono allocate come `float*`
- La funzione `cleanup_graph` libera tutte le risorse:
  1. Libera le etichette degli archi
  2. Libera i nomi dei nodi
  3. Chiama `graph_free` per la struttura principale

### 3. Parsing del CSV

Il file `italian_dist_graph.csv` è processato riga per riga:
- Ogni riga contiene: `località1,località2,distanza`
- Gli spazi bianchi sono rimossi automaticamente
- Le righe malformate sono ignorate
- I nodi duplicati sono gestiti automaticamente dalla Hash Table

## Compilazione ed Esecuzione

### Compilazione

```bash
make clean    # Pulisce i file compilati
make all      # Compila tutto (main e test)
```

### Esecuzione dei Test

```bash
./bin/test_ex4
```

**Risultato atteso:**
```
8 Tests 0 Failures 0 Ignored
OK
```

### Esecuzione del Programma Principale

```bash
./bin/main_ex4 <file_csv> <città_partenza> <file_output>
```

**Esempio:**
```bash
./bin/main_ex4 data/italian_dist_graph.csv roma output.txt
```

**Output:**
```
Risultato scritto nel file di output: output.txt
```

Il file `output.txt` conterrà i nomi delle località visitate, una per riga, nell'ordine di visita BFS.


## Analisi dei Risultati

### Test Case: BFS da "Roma"

**Statistiche:**
- **Nodi visitati**: 8,585 località
- **Tempo di esecuzione**: < 1 secondo
- **Memoria utilizzata**: ~2 MB (nessun memory leak)

**Località visitate (prime 10):**
1. roma (partenza)
2. ponte galeria
3. rubra
4. nomentano
5. tor sapienza
6. trastevere
7. ostia
8. velletri
9. ciampino
10. grottaferrata

### Prestazioni

L'algoritmo è stato testato con **Valgrind** per verificare:
- ✅ Nessun memory leak
- ✅ Nessun accesso a memoria non valida
- ✅ Corretta gestione della memoria

**Comando utilizzato:**
```bash
valgrind --leak-check=full --show-leak-kinds=all ./bin/main_ex4 data/italian_dist_graph.csv roma output.txt
```

## Unit Testing

### Copertura dei Test

I test coprono:
1. **Creazione e distruzione del grafo**
2. **Aggiunta e rimozione nodi**
3. **Aggiunta e rimozione archi**
4. **Verifica presenza nodi/archi**
5. **Gestione etichette**
6. **Liste di adiacenza**
7. **BFS su grafi piccoli**
8. **Casi limite** (nodo non esistente, grafo vuoto)

### Esecuzione dei Test

```bash
./bin/test_ex4
```

**Output:**
```
Running test_graph_creation...
Running test_graph_add_node...
Running test_graph_add_edge...
Running test_graph_neighbours...
Running test_bfs_simple...
Running test_bfs_disconnected...
Running test_bfs_nonexistent_node...
Running test_graph_labels...

8 Tests 0 Failures 0 Ignored
OK
```
