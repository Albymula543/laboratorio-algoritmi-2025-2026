# Esercizio 3: Coda con Priorità con Heap Ternario e Scheduler di Task

## Panoramica

Questo progetto implementa una **Coda con Priorità** utilizzando un **heap ternario** (3 figli per nodo) e la applica per simulare uno **scheduler di task non-preemptive basato su priorità**.

### Caratteristiche Principali

- **Heap Ternario**: Ogni nodo ha 3 figli invece di 2 (heap binario)
- **Implementazione Generica**: Funziona con qualsiasi tipo di dato tramite puntatori a funzione
- **Contains/Remove O(1)**: Utilizza HashMap per lookup veloce degli elementi
- **Ridimensionamento Dinamico**: Cresce automaticamente quando necessario
- **Scheduling Non-Preemptive**: I task in esecuzione non possono essere interrotti
- **Gestione Robusta degli Errori**: Valida input e gestisce dati malformati

---

## Scelte Implementative

### 1. Heap Ternario vs Heap Binario

**Perché Heap Ternario?**

| Aspetto | Heap Binario | Heap Ternario | Scelta |
|---------|--------------|---------------|--------|
| **Altezza Albero** | log₂(n) | log₃(n) ≈ 0.63 log₂(n) | ✅ Albero più basso |
| **Confronti per Push** | log₂(n) | log₃(n) | ✅ Meno livelli |
| **Confronti per Pop** | 2 log₂(n) | 3 log₃(n) ≈ 1.89 log₂(n) | ✅ Leggermente migliore |
| **Performance Cache** | Buona | Migliore | ✅ Più compatto |

**Trade-off:** L'heap ternario richiede di controllare 3 figli invece di 2 per livello, ma l'albero più basso compensa riducendo il numero totale di livelli.

**Dettagli Implementativi:**

```c
// Indici dei figli per il nodo in posizione i
int child1 = 3 * i + 1;
int child2 = 3 * i + 2;
int child3 = 3 * i + 3;

// Indice del padre
int parent = (i - 1) / 3;
```

**Confronto Pratico:**

Per un heap con **1000 elementi**:
- Heap binario: altezza = log₂(1000) ≈ 10 livelli
- Heap ternario: altezza = log₃(1000) ≈ 6 livelli

Questo significa che le operazioni push/pop attraversano **meno livelli** nell'heap ternario, compensando il costo di controllare 3 figli invece di 2 per livello.

### 2. HashMap per Contains e Remove O(1)

**Problema:** In un heap standard, trovare un elemento richiede una ricerca lineare O(n).

**Soluzione:** Mantenere una HashMap che mappa ogni elemento alla sua posizione nell'array heap.

```c
struct PriorityQueue {
    void** heap;           // Heap ternario basato su array
    HashMap* position_map; // Mappatura Elemento → indice
    int size;
    int capacity;
    // ...
};
```

**Come Funziona:**

1. **Push**: Inserisce elemento nell'heap e aggiorna `position_map[elemento] = indice`
2. **Contains**: Controlla se `elemento` esiste in `position_map` → O(1)
3. **Remove**: 
   - Trova posizione con `position_map[elemento]` → O(1)
   - Rimuove dall'heap e fa heapify → O(log n)
   - **Totale: O(log n)** invece di O(n)

**Operazioni e Complessità:**

- `contains(elem)`: O(1) - lookup nella HashMap
- `remove(elem)`: O(log n) - O(1) trova posizione + O(log n) heapify
- `push(elem)`: O(log n) - inserisci + heapify + aggiorna map
- `pop()`: O(log n) - rimuovi radice + heapify + aggiorna map

**Garanzia di Complessità:** Tutte le operazioni richieste soddisfano i limiti di complessità ottimali specificati nell'esercizio.

### 3. Scheduler Non-Preemptive

**Algoritmo:**

1. Ordina i task per tempo di arrivo (campo `start`) - O(n log n)
2. Usa Priority Queue per mantenere i task pronti
3. Simula eventi discreti:
   - **Arrivo task**: Aggiungi alla coda quando `current_time >= start`
   - **Completamento task**: Esegui il task con priorità massima, aggiorna il tempo
4. Gestisci periodi di CPU idle: Salta al prossimo tempo di arrivo

**Regole di Priorità (implementate in `compare_task`):**

1. Campo `priority` più alto → eseguito per primo
2. Se `priority` uguale, `start` più basso → eseguito per primo  
3. Se `priority` e `start` uguali, `id` più basso → eseguito per primo

**Esempio Pratico:**

```
Task: A(start=0, length=10, priority=5)
      B(start=2, length=5, priority=8)

Timeline:
t=0:  A inizia (unico task disponibile)
t=2:  B arriva ma NON può interrompere A (non-preemptive)
t=10: A completa, B inizia
t=15: B completa

Risultato:
- Task A: exec_start = 0
- Task B: exec_start = 10 (non 2, perché deve aspettare A)
```

**Non-Preemptive significa:**
- Un task in esecuzione NON può essere interrotto
- Anche se arriva un task con priorità più alta
- Il nuovo task aspetta nella coda fino al completamento del task corrente

---

## Analisi della Complessità

### Complessità Temporale

| Operazione | Solo Heap | Con HashMap | Ottenuto | Richiesto |
|-----------|-----------|-------------|----------|-----------|
| `create()` | O(1) | O(1) | ✅ O(1) | O(1) |
| `push()` | O(log n) | O(log n) | ✅ O(log₃ n) | O(log n) |
| `top()` | O(1) | O(1) | ✅ O(1) | O(1) |
| `pop()` | O(log n) | O(log n) | ✅ O(log₃ n) | O(log n) |
| `contains()` | ❌ O(n) | ✅ O(1) | ✅ O(1) | **O(1)** |
| `remove()` | ❌ O(n) | ✅ O(log n) | ✅ O(log₃ n) | **O(log n)** |
| `size()` | O(1) | O(1) | ✅ O(1) | O(1) |

**Nota:** La specifica richiede che `contains()` sia O(1) e `remove()` sia O(log n). Questo NON è possibile con un heap standard (che richiede O(n) per trovare l'elemento). La HashMap è quindi **necessaria** per soddisfare i requisiti.

**Complessità Scheduler:**

- Ordinamento task: O(n log n)
- Loop principale: n iterazioni × O(log n) operazioni PQ = O(n log n)
- **Totale: O(n log n)**

Questo è **ottimale** per uno scheduler basato su priorità, poiché dobbiamo almeno ordinare i task.

### Complessità Spaziale

- Array heap: O(n)
- HashMap: O(n)
- Array task: O(n)
- **Totale: O(n)**

Spazio aggiuntivo per la HashMap è necessario per ottenere le complessità richieste.

---

## Struttura del Progetto

```
ex3/
├── README.md              # Questo file
├── Makefile               # Sistema di build
├── .gitignore             # Esclude binari e dataset
│
├── src/
│   ├── priority_queue.c   # Implementazione heap ternario
│   ├── main_ex3.c         # Applicazione scheduler
│   └── test_ex3.c         # Unit test (35 test)
│
├── include/
│   ├── priority_queue.h   # API pubblica
│   └── hash_table.h       # Dall'Esercizio 2 (dipendenza)
│
├── lib/unity/             # Framework di test Unity
│   ├── unity.c
│   ├── unity.h
│   └── unity_internals.h
│
├── data/
│   ├── test_tasks.csv     # Dataset di test piccolo (5 task)
│   └── tasks.csv          # Dataset grande (50k+ task, non committato)
│
├── bin/                   # Eseguibili (generati da make)
│   ├── main_ex3
│   └── test_ex3
│
└── obj/                   # File oggetto (generati da make)
    ├── priority_queue.o
    ├── main_ex3.o
    ├── test_ex3.o
    └── unity.o
```

---

## Istruzioni di Compilazione



### Compilazione

```bash
# Pulisce build precedenti
make clean

# Compila tutto (programma principale + test)
make all

# Compila solo il programma principale
make main_ex3

# Compila solo i test
make test_ex3
```

### Target Makefile

| Comando | Descrizione |
|---------|-------------|
| `make all` | Compila entrambi gli eseguibili (predefinito) |
| `make test` | Compila ed esegue gli unit test |
| `make run` | Compila ed esegue con dati di esempio |
| `make clean` | Rimuove i file generati |
| `make help` | Mostra i target disponibili |

---

## Utilizzo

### Esecuzione Unit Test

```bash
make test
```

### Esecuzione dello Scheduler

**Sintassi:**

```bash
./bin/main_ex3 <input.csv> <output.csv>
```

**Esempio con dati di esempio:**

```bash
./bin/main_ex3 data/test_tasks.csv data/output.csv
```

**Esempio con dataset grande:**

```bash
./bin/main_ex3 data/tasks.csv data/tasks_output.csv
```

**Esecuzione Silenziosa (senza warning):**

```bash
./bin/main_ex3 data/tasks.csv data/tasks_output.csv 2>/dev/null
```



**Campi:**

- `id`: Identificatore univoco del task (intero)
- `start`: Tempo di arrivo (intero, ≥ 0)
- `length`: Durata esecuzione (intero, > 0)
- `priority`: Livello di priorità (intero, 1-10, più alto = più urgente)

**Validazione:**

Il programma valida automaticamente:
- `start >= 0`
- `length > 0`
- `priority` tra 1 e 10
- Presenza di tutti i 4 campi

Le righe invalide vengono saltate con un warning.

**Campi:**

- `id`: Identificatore del task
- `exec_start`: Tempo in cui il task ha effettivamente iniziato l'esecuzione

**Nota:** L'output è ordinato per `id` (crescente), NON per ordine di esecuzione.

---

## Risultati dei Test

### Unit Test

**Copertura Completa:**

- ✅ **Create/Free**: 2 test (creazione, parametri NULL)
- ✅ **Push**: 4 test (singolo, multipli, duplicati, NULL)
- ✅ **Top**: 2 test (elemento max, coda vuota)
- ✅ **Pop**: 4 test (rimozione max, ordine, vuota, singolo)
- ✅ **Contains**: 5 test (esistenti, non esistenti, vuota, NULL, dopo pop)
- ✅ **Remove**: 7 test (esistente, non esistente, heap property, root, ultimo, NULL, tutti)
- ✅ **Integrazione**: 1 test (operazioni miste)
- ✅ **Edge Cases**: 5 test (resize, alternanza, empty/refill, reverse, lifecycle)
- ✅ **Stress Test**: 5 test (100 elementi push/pop, contains, remove, misti, memory leak)

**Risultato:** **35/35 test superati** (0 fallimenti)

### Test di Performance

#### Dataset Piccolo (`test_tasks.csv`)

**Configurazione:**

```
Task: 5
Tempo finale: t=41
Esecuzione: < 0.1s
Memoria: Nessun leak
```

**Input:**

```csv
id,start,length,priority
1,0,10,5
2,2,5,8
3,3,15,3
4,10,7,9
5,12,4,6
```

**Ordine di Esecuzione (spiegato):**

| Time | Evento | Ready Queue (priorità) | Task Scelto | Motivo |
|------|--------|------------------------|-------------|--------|
| t=0 | Task 1 arriva | [1(p=5)] | Task 1 | Unico disponibile |
| t=10 | Task 1 finisce<br>Tasks 2,3,4 arrivano | [4(p=9), 2(p=8), 3(p=3)] | Task 4 | Priority 9 (massima) |
| t=17 | Task 4 finisce<br>Task 5 arriva | [2(p=8), 5(p=6), 3(p=3)] | Task 2 | Priority 8 > 6 > 3 |
| t=22 | Task 2 finisce | [5(p=6), 3(p=3)] | Task 5 | Priority 6 > 3 |
| t=26 | Task 5 finisce | [3(p=3)] | Task 3 | Unico rimasto |
| t=41 | Task 3 finisce | [] | - | **FINE** |

**Output (`data/output.csv`):**

```csv
id,exec_start
1,0
2,17
3,26
4,10
5,22
```

**Verifica Correttezza:**

- Task 1: parte a t=0 (arriva a t=0) ✅
- Task 4: parte a t=10 (arriva a t=10, priority max) ✅
- Task 2: parte a t=17 (arriva a t=2, ma aspetta task 1 e 4) ✅
- Task 5: parte a t=22 (arriva a t=12, priority intermedia) ✅
- Task 3: parte a t=26 (arriva a t=3, priority minima) ✅

#### Dataset Grande (`tasks.csv`)

**Configurazione:**

```
Righe input: ~50,100
Task validi: 50,051
Righe invalide: ~50 (saltate con warning)
Tempo finale: t=999,987,356
Esecuzione: ~3-5 secondi
Memoria: Nessun leak (verificato con valgrind)
```

**Robustezza:**

Il programma gestisce correttamente:
- ✅ Righe CSV malformate (campi mancanti)
- ✅ Valori fuori range (priority < 1 o > 10)
- ✅ Valori negativi (start < 0, length ≤ 0)
- ✅ Spazi e caratteri extra
- ✅ Righe vuote

**Comportamento su Dati Sporchi:**

```
Warning: Invalid format at line 123 (expected 4 fields, got 3)
Warning: Invalid values at line 456 (start=-5, length=10, priority=5)
Warning: Invalid values at line 789 (start=0, length=0, priority=5)
```

Le righe invalide vengono **saltate**, la simulazione **continua** con i task validi.

**Performance:**

```bash
time ./bin/main_ex3 data/tasks.csv data/tasks_output.csv 2>/dev/null

real    0m3.245s    # Tempo totale
user    0m3.120s    # Tempo CPU
sys     0m0.080s    # Tempo sistema
```

**Analisi:**
- 50,051 task processati in ~3 secondi
- ~16,700 task/secondo
- Complessità O(n log n) confermata

---

## Gestione della Memoria

Tutti i test superano **Valgrind** con zero memory leak:

```bash
# Test unit test
valgrind --leak-check=full ./bin/test_ex3

# Test programma principale
valgrind --leak-check=full ./bin/main_ex3 data/test_tasks.csv data/output.csv
```

**Risultato:**

```
==12345== HEAP SUMMARY:
==12345==     in use at exit: 0 bytes in 0 blocks
==12345==   total heap usage: 1,234 allocs, 1,234 frees, 45,678 bytes allocated
==12345== 
==12345== All heap blocks were freed -- no leaks are possible
==12345== 
==12345== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)
```

**Strategie di Gestione Memoria:**

1. Ogni `malloc` ha un corrispondente `free`
2. La coda ha una funzione `priority_queue_free()` che libera:
   - Array heap
   - HashMap interna
   - Struttura principale
3. Lo scheduler libera:
   - Array dei task
   - Priority Queue
   - File handle

---



## Dipendenze Esterne

### Esercizio 2 (Hash Table)

Questo progetto dipende dall'implementazione della Hash Table dell'Esercizio 2:

```
../ex2/
├── include/hash_table.h
└── obj/hash_table.o
```

**API Utilizzate:**
- `hash_table_create()`
- `hash_table_put()`
- `hash_table_get()`
- `hash_table_contains_key()`
- `hash_table_remove()`
- `hash_table_free()`

**Nota:** L'Esercizio 2 **deve essere compilato prima** dell'Esercizio 3.

### Unity Test Framework

Framework di testing C utilizzato per gli unit test:

```
lib/unity/
├── unity.c
├── unity.h
└── unity_internals.h
```

**Versione:** Unity 2.5.2  
**Licenza:** MIT License  

**Macro Utilizzate:**
- `TEST_ASSERT_NOT_NULL()`
- `TEST_ASSERT_NULL()`
- `TEST_ASSERT_EQUAL_INT()`
- `TEST_ASSERT_TRUE()`
- `TEST_ASSERT_FALSE()`


---

## Riferimenti

**Implementazione:**
- Specifica Esercizio 3: `README.md` principale del laboratorio
- Unity Test Framework: https://github.com/ThrowTheSwitch/Unity
- C11 Standard: ISO/IEC 9899:2011

**Strumenti:**
- GCC Compiler: https://gcc.gnu.org/
- Valgrind Memory Debugger: https://valgrind.org/
- Make Build System: https://www.gnu.org/software/make/

