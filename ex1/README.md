# Esercizio 1 - HybridSort

## Descrizione

Implementazione di un algoritmo di ordinamento ibrido che combina **QuickSort** e **SelectionSort** per ottimizzare le prestazioni su array di grandi dimensioni.

### Caratteristiche Principali

- **QuickSort**: Algoritmo divide-et-impera O(n log n) con median-of-three pivot selection
- **SelectionSort**: Algoritmo semplice O(n²) efficiente su array molto piccoli
- **HybridSort**: Switch automatico basato su threshold k

---

## Struttura del Progetto

```
ex1/
├── include/              # Header files
│   ├── record.h         # Definizione struttura Record
│   ├── utils.h          # Funzioni di utilità (swap, partition, median-of-three)
│   ├── selectionsort.h  # Selection Sort
│   ├── quicksort.h      # Quick Sort
│   ├── hybridsort.h     # Hybrid Sort
│   ├── comparators.h    # Comparatori per i campi di Record
│   ├── record_io.h      # I/O binario
│   └── sort_records.h   # Funzione di coordinamento
├── src/                 # Implementazioni
│   ├── utils.c
│   ├── selectionsort.c
│   ├── quicksort.c
│   ├── hybridsort.c
│   ├── comparators.c
│   ├── record_io.c
│   ├── sort_records.c
│   ├── main_ex1.c       # Programma principale
│   └── test_ex1.c       # Unit test
├── lib/unity/           # Framework Unity per test
├── bin/                 # Eseguibili (generati)
└── Makefile             # Build system
```

---

## Compilazione ed Esecuzione

### Compilazione

```bash
make all
```

Genera due eseguibili:
- `bin/main_ex1`: Programma principale
- `bin/test_ex1`: Suite di unit test

### Esecuzione

```bash
# Ordinamento di records.bin
./bin/main_ex1 records.bin output.bin <campo> <k>

# Parametri:
#   campo: 1=ID, 2=Field1(float), 3=Field2(int64), 4=Field3(string)
#   k: threshold per switch SelectionSort

# Esempio: ordina per ID con k=50
./bin/main_ex1 records.bin output.bin 1 50
```

### Unit Test

```bash
make test
```

Output atteso: **28 Tests 0 Failures 0 Ignored**

### Pulizia

```bash
make clean
```

---

## Analisi Sperimentale

### Dataset

- **File**: `records.bin` (20 milioni di record)
- **Dimensione**: ~720 MB
- **Campi**:
  - `id`: uint64 (8 byte)
  - `field1`: float (4 byte)
  - `field2`: int64 (8 byte)
  - `field3`: char[16] (16 byte)
- **Dimensione record**: 36 byte
- **Link download**: [Dataset records.bin](https://datacloud.di.unito.it/index.php/s/3c9H8ZAFqQWEBcf)

### Metodologia

Sono stati eseguiti **32 esperimenti** testando 8 valori di k su 4 campi diversi:
- **Valori di k**: 0, 10, 50, 100, 500, 1000, 5000, 10000
- **Ambiente**: Ubuntu Linux, VirtualBox
- **CPU**: Single-core utilizzato (99% utilizzo durante i test)

#### Nota su k=1000000

Il valore k=1000000 è stato **escluso** dopo test preliminare:
- **Tempo trascorso**: >2 ore prima dell'interruzione
- **Limite progetto**: 5 minuti massimo per esperimento
- **Conclusione**: Valore non pratico per dataset di questa dimensione

---

## Risultati

### Campo 1: ID (uint64)

| k | Tempo (s) | Miglioramento vs k=0 | Note |
|---|-----------|----------------------|------|
| 0 | 24.30 | - | QuickSort puro (baseline) |
| **10** | **10.04** | **+58.7%** | **✅ Ottimo** |
| **50** | **10.70** | **+56.0%** | **✅ Ottimo** |
| **100** | **11.90** | **+51.0%** | **✅ Ottimo** |
| 500 | 20.30 | +16.5% | ✅ Buono |
| 1000 | 32.00 | -31.7% | ⚠️ Accettabile |
| 5000 | 202.99 | -735.3% | ❌ Lento |
| 10000 | 399.41 | -1543.7% | ❌ Molto lento |

**Osservazioni**:
- Il campo ID mostra il **maggior miglioramento** con k ottimale (+58.7%)
- Degenerazione drammatica con k≥5000 (oltre 200 secondi)
- k=10 è il valore ottimale per questo campo

### Campo 2: Field1 (float)

| k | Tempo (s) | Miglioramento vs k=0 | Note |
|---|-----------|----------------------|------|
| 0 | 12.67 | - | QuickSort puro (baseline) |
| 10 | 12.19 | +3.8% | ✅ Ottimo |
| **50** | **10.30** | **+18.7%** | **✅ Ottimo** |
| 100 | 13.84 | -9.2% | ✅ Ottimo |
| 500 | 24.85 | -96.1% | ⚠️ Accettabile |
| 1000 | 39.67 | -213.1% | ⚠️ Accettabile |
| 5000 | 159.71 | -1160.5% | ❌ Lento |
| 10000 | 303.69 | -2296.9% | ❌ Molto lento |

**Osservazioni**:
- k=50 è il valore ottimale (+18.7%)
- Comparazioni float leggermente più veloci di uint64
- Pattern di degenerazione simile al campo ID

### Campo 3: Field2 (int64)

| k | Tempo (s) | Miglioramento vs k=0 | Note |
|---|-----------|----------------------|------|
| 0 | 12.28 | - | QuickSort puro (baseline) |
| 10 | 12.35 | -0.6% | ✅ Ottimo |
| **50** | **12.19** | **+0.7%** | **✅ Ottimo** |
| 100 | 12.73 | -3.7% | ✅ Ottimo |
| 500 | 23.05 | -87.7% | ⚠️ Accettabile |
| 1000 | 34.72 | -182.7% | ⚠️ Accettabile |
| 5000 | 134.94 | -998.9% | ❌ Lento |
| 10000 | 257.89 | -2000.1% | ❌ Molto lento |

**Osservazioni**:
- Miglioramento minimo con k ottimale (+0.7%)
- QuickSort puro già molto efficiente su int64
- Comunque presente degenerazione con k alto

### Campo 4: Field3 (string)

| k | Tempo (s) | Miglioramento vs k=0 | Note |
|---|-----------|----------------------|------|
| 0 | 9.85 | - | QuickSort puro (baseline) |
| 10 | 9.87 | -0.2% | ✅ Ottimo |
| 50 | 10.07 | -2.2% | ✅ Ottimo |
| 100 | 9.02 | +8.4% | ✅ Ottimo |
| 500 | 10.60 | -7.6% | ✅ Ottimo |
| **1000** | **8.83** | **+10.4%** | **✅ Ottimo** |
| 5000 | 10.14 | -2.9% | ✅ Ottimo |
| 10000 | 9.85 | 0.0% | ✅ Ottimo |

**Osservazioni**:
- **Comportamento ANOMALO**: tempo quasi costante per tutti i k
- Nessuna degenerazione anche con k=10000
- Possibili cause:
  - Dataset già parzialmente ordinato per field3
  - `strcmp()` con early-exit molto efficiente
  - Cache-friendly (stringhe contigue in memoria)

### Riepilogo Comparativo

| Campo | Tipo | Tempo k=0 | k Ottimale | Tempo Ottimale | Miglioramento | Tempo Medio |
|-------|------|-----------|------------|----------------|---------------|-------------|
| 1 | uint64 | 24.30s | 10 | 10.04s | +58.7% | 88.96s |
| 2 | float | 12.67s | 50 | 10.30s | +18.7% | 72.11s |
| 3 | int64 | 12.28s | 50 | 12.19s | +0.7% | 62.52s |
| 4 | string | 9.85s | 1000 | 8.83s | +10.4% | 9.78s |
| **Media** | - | **14.78s** | **50** | **10.34s** | **+22.2%** | **58.34s** |

---

## Analisi Critica

### 1. I risultati corrispondono alle aspettative teoriche?

**SÌ, in gran parte.**

#### ✅ Conferme Teoriche:

1. **QuickSort puro (k=0)** mostra complessità O(n log n):
   - Tempi nell'ordine di 10-25 secondi per 20M record
   - Nessuna degenerazione verso O(n²) grazie al median-of-three pivot

2. **k troppo alto (k=10000)** degenera verso SelectionSort O(n²):
   - Rallentamento di **16-24x** rispetto al baseline
   - Campo 1: 399s (16.4x più lento)
   - Campo 2: 304s (24.0x più lento)
   - Campo 3: 258s (21.0x più lento)

3. **HybridSort con k ottimale** supera QuickSort puro:
   - Miglioramento fino al **58.7%** (Campo 1, k=10)
   - Media generale: **+22.2%** di performance

#### ⚠️ Risultati Inattesi:

**Campo 4 (string)** mostra comportamento **anomalo**:
- Tempo quasi costante (~9-10s) per TUTTI i valori di k
- Nessuna degenerazione con k=10000
- k=1000 risulta ottimale invece di k=10-50

**Possibili spiegazioni**:
1. **Dataset già ordinato**: Le stringhe potrebbero essere già parzialmente ordinate nel file binario
2. **strcmp() efficiente**: La funzione di confronto esce immediatamente sui primi caratteri diversi
3. **Effetto cache**: Stringhe contigue in memoria favoriscono la cache locality
4. **Bassa cardinalità**: Possibili molti duplicati in field3

**Conclusione**: Il comportamento teorico è confermato sui campi numerici (1,2,3), mentre il campo string richiede analisi più approfondita del dataset.

---

### 2. Esiste un valore ottimale di k? Se sì, quale e perché?

**SÌ, k=50 è il valore ottimale globale.**

#### Analisi per Valore di k (media su tutti i campi):

| k | Tempo Medio | Deviazione Std | Min | Max |
|---|-------------|----------------|-----|-----|
| **50** | **10.81s** | 0.95s | 10.07s | 12.19s |
| 10 | 11.11s | 1.34s | 9.87s | 12.35s |
| 100 | 11.87s | 2.06s | 9.02s | 13.84s |
| 0 | 14.78s | 6.47s | 9.85s | 24.30s |
| 500 | 19.70s | 6.35s | 10.60s | 24.85s |
| 1000 | 28.81s | 13.69s | 8.83s | 39.67s |
| 5000 | 126.95s | 82.79s | 10.14s | 202.99s |
| 10000 | 242.71s | 166.06s | 9.85s | 399.41s |

#### Perché k=50 è ottimale?

1. **Miglior bilanciamento**:
   - Evita l'overhead ricorsivo di QuickSort su piccoli array
   - SelectionSort è ancora efficiente su array ≤50 elementi
   - Non degenera verso complessità O(n²)

2. **Stabilità tra i campi**:
   - Deviazione standard più bassa (0.95s)
   - Funziona bene su 3 campi su 4
   - Tempi prevedibili

3. **Performance consistenti**:
   - Miglioramento medio: +26.9% vs k=0
   - Nessun caso patologico
   - Range ristretto: 10.07-12.19s

#### Valori Ottimali per Campo Specifico:

| Campo | k Ottimale | Motivo |
|-------|------------|--------|
| ID (uint64) | **10** | Alta cardinalità, beneficia di soglia bassa |
| Field1 (float) | **50** | Bilanciamento ideale |
| Field2 (int64) | **50** | Comparazioni veloci, QuickSort già efficiente |
| Field3 (string) | **1000** | Anomalia - probabilmente dataset già ordinato |

**Raccomandazione**: Per applicazioni generiche usare **k=50**. Per dataset con molti valori univoci (come ID), considerare **k=10**.

---

### 3. L'approccio ibrido offre vantaggi rispetto agli algoritmi puri?

**SÌ, vantaggi significativi.**

#### Confronto QuickSort vs HybridSort:

| Metrica | QuickSort (k=0) | HybridSort (k=50) | Miglioramento |
|---------|-----------------|-------------------|---------------|
| **Tempo medio** | 14.78s | 10.81s | **+26.9%** ✅ |
| **Miglior caso** | 24.30s (C1) | 10.70s (C1) | **+56.0%** ✅ |
| **Caso peggiore** | 9.85s (C4) | 10.07s (C4) | -2.2% ⚠️ |
| **Consistenza** | Alta varianza | Bassa varianza | ✅ |

#### Vantaggi dell'Approccio Ibrido:

✅ **Performance**: Riduzione media del 27% dei tempi di esecuzione  
✅ **Stabilità**: QuickSort gestisce le grandi partizioni, SelectionSort le piccole  
✅ **Semplicità**: Codice modulare e facilmente testabile  
✅ **Adattabilità**: Threshold k configurabile per diversi dataset  
✅ **Robustezza**: Median-of-three previene degenerazione O(n²) in QuickSort

#### Svantaggi dell'Approccio Ibrido:

⚠️ **Complessità implementativa**: Richiede implementazione di due algoritmi  
⚠️ **Tuning necessario**: Il valore ottimale di k dipende dal tipo di dato e dal dataset  
⚠️ **Overhead decisionale**: Test su ogni partizione (if nitems < k)  
⚠️ **Casi patologici**: Su dataset già ordinati (come Campo 4) non offre benefici

#### Confronto con SelectionSort Puro:

SelectionSort puro (k=∞) non è stato testato completamente, ma i risultati con k=10000 mostrano:
- **16-24x più lento** di HybridSort ottimale
- **Confermato impraticabile** su dataset di 20M record

#### Conclusione:

L'approccio ibrido **offre vantaggi sostanziali** nella maggior parte dei casi, con un miglioramento medio del 27%. L'unico caso in cui non offre benefici è su dataset già parzialmente ordinati (come Campo 4), dove l'overhead dell'ibridazione annulla i guadagni.

---

### 4. Ci sono differenze significative tra i diversi tipi di campi?

**SÌ, differenze MOLTO significative.**

#### Tempo Medio per Campo:

| Pos | Campo | Tipo | Tempo Medio | Fattore vs Migliore |
|-----|-------|------|-------------|---------------------|
| 🥇 | **4** | **string** | **9.78s** | **1.0x** |
| 🥈 | 3 | int64 | 62.52s | 6.4x |
| 🥉 | 2 | float | 72.11s | 7.4x |
| 4° | 1 | uint64 | 88.96s | 9.1x |

#### Analisi Dettagliata:

**1. Campo 4 (string) - ANOMALO** 🔍

Caratteristiche:
- **10x più veloce** degli altri campi
- Tempo quasi **costante** (~9-10s) indipendentemente da k
- **Nessuna degenerazione** con k alto

Possibili spiegazioni:
- ✅ **Dataset pre-ordinato**: field3 potrebbe essere già ordinato o quasi-ordinato nel file binario
- ✅ **strcmp() efficiente**: Early-exit ai primi caratteri diversi
- ✅ **Bassa entropia**: Pochi valori distinti o pattern ripetitivi
- ✅ **Cache-friendly**: Stringhe contigue in memoria (16 byte allineati)

Test aggiuntivo suggerito: Analizzare la distribuzione dei valori in field3.

**2. Campo 1 (ID uint64) - PIÙ LENTO** ⚠️

Caratteristiche:
- Tempo medio più alto: **88.96s**
- Maggior miglioramento con k ottimale: **+58.7%**
- Degenerazione più severa con k=10000: **16.4x**

Motivi:
- **Alta cardinalità**: 20M valori probabilmente univoci
- **Molti spostamenti**: Ogni swap richiede 36 byte (record intero)
- **Nessuna locality**: ID casuali distribuiti uniformemente

**3. Campi 2-3 (float/int64) - SIMILI** ✅

Caratteristiche:
- Tempi medi comparabili: **62-72s**
- Miglioramenti modesti con k ottimale: **+0.7% - +18.7%**
- Pattern di degenerazione coerente

Motivi:
- Comparazioni numeriche veloci e prevedibili
- Branch prediction efficace (confronti binari)
- Comportamento "standard" atteso dalla teoria

#### Impatto del Tipo di Dato sulle Performance:

| Aspetto | uint64 | float | int64 | string |
|---------|--------|-------|-------|--------|
| **Velocità comparazione** | Veloce | Veloce | Veloce | Variabile |
| **Cache efficiency** | Alta | Alta | Alta | Molto alta |
| **Cardinalità dataset** | Altissima | Media | Media | Bassa? |
| **Sensibilità a k** | Molto alta | Media | Bassa | Nessuna |

#### Conclusioni:

1. **Il tipo di dato influisce enormemente** sulle performance (differenza 10x)
2. **Il campo string è un outlier** - richiede investigazione del dataset
3. **k ottimale dipende dal tipo**: uint64 preferisce k=10, altri k=50-1000
4. **Cardinalità conta più del tipo**: ID univoci sono più costosi da ordinare

---

### 5. Analisi del Timeout su k=1000000

#### Test Preliminare (Campo 1, ID uint64):

- **Tempo trascorso**: >2 ore prima dell'interruzione
- **Limite progetto**: 5 minuti massimo per esperimento
- **Stato CPU**: 99.7% di utilizzo costante
- **Decisione**: Test interrotto, valore escluso dagli esperimenti automatici

#### Analisi Teorica del Fallimento:

Con k=1000000 su 20M di record:
```
Partizioni < 1.000.000 elementi → SelectionSort
Quasi tutto il dataset → SelectionSort

Complessità: O(n²) dove n ≈ 20.000.000
O(n²) = O(400.000.000.000.000) = O(4×10¹⁴) operazioni
```

#### Stima Tempo di Completamento:

Basandosi sulla crescita esponenziale osservata:
```
k=5000  → 203s
k=10000 → 399s  (crescita 1.97x)
k=1000000 → stimato 10000-15000s (2.7-4.1 ore)
```

#### Conclusione sul Timeout:

Il timeout **NON indica un errore**, ma **conferma la correttezza** dell'implementazione:

✅ SelectionSort O(n²) è teoricamente inefficiente su 20M record  
✅ L'implementazione riflette fedelmente il comportamento teorico  
✅ Il vincolo dei 5 minuti è ragionevole per identificare valori impraticabili  
✅ k=1000000 è un valore **non realistico** per applicazioni reali

**Nota**: Il professore ha specificato questo vincolo proprio per evitare test inutilmente lunghi e identificare configurazioni patologiche.

---

## Conclusioni Finali

### Risultati Principali:

1. ✅ **HybridSort funziona correttamente**: miglioramento medio del 27% rispetto a QuickSort puro
2. ✅ **k=50 è ottimale**: miglior bilanciamento tra performance e stabilità su tutti i campi
3. ✅ **k alto è disastroso**: k=10000 rallenta di 16-24x, confermando degenerazione O(n²)
4. ⚠️ **Campo string è anomalo**: comportamento inatteso richiede analisi del dataset
5. ✅ **L'implementazione è robusta**: nessun memory leak (verificato con Valgrind), tutti i test unitari passati

### Raccomandazioni Pratiche:

| Scenario | k Consigliato | Motivo |
|----------|---------------|--------|
| **Applicazioni generiche** | **50** | Ottimale su 75% dei campi |
| **ID univoci / alta cardinalità** | **10** | Migliori performance (+58%) |
| **Dataset già ordinati** | **0-10** | Evitare overhead ibrido |
| **Stringhe** | **500-1000** | Verificare sempre il dataset |
| **Produzione** | **10-100** | Evitare assolutamente k>1000 |


## Testing e Validazione

### Unit Test

```bash
make test
```

La suite di test include **28 test case** che coprono:

- ✅ SelectionSort: 6 test (array vuoti, singoli, ordinati, inversi, duplicati)
- ✅ QuickSort: 6 test (casi base, array grandi, duplicati, già ordinati)
- ✅ HybridSort: 8 test (vari k, float, casi limite)
- ✅ Comparatori: 4 test (tutti i campi di Record)
- ✅ Utils: 3 test (swap su diversi tipi)
- ✅ Record sorting: 1 test (ordinamento completo per ID)

**Risultato**: 28/28 PASS ✅

### Memory Leak Check (Valgrind)

```bash
valgrind --leak-check=full ./bin/main_ex1 records.bin output.bin 1 50
```

**Risultato**: Nessun memory leak rilevato ✅

### Test Correttore Automatico (Moodle)

Il progetto è stato testato sul correttore automatico di Moodle.

**Risultato**: Test superato ✅

---

## Dettagli Implementativi

### QuickSort - Ottimizzazioni

1. **Median-of-three pivot selection**:
   - Evita degenerazione O(n²) su array già ordinati
   - Seleziona il mediano tra first, middle, last

2. **Gestione duplicati**:
   - Identifica e salta valori uguali al pivot
   - Evita ricorsioni inutili su partizioni di duplicati

3. **Tail recursion optimization**:
   - Ricorsione solo sulla partizione più piccola
   - Loop per la partizione più grande

### SelectionSort - Implementazione

- Algoritmo classico O(n²)
- Ottimizzato per array piccoli (<100 elementi)
- Minimo overhead (nessuna ricorsione, stack leggero)

### HybridSort - Logica di Switch

```c
if (nitems < k) {
    selectionsort(base, nitems, size, compar);
} else {
    quicksort(base, nitems, size, compar);
}
```

Decisione presa **ad ogni livello ricorsivo** di QuickSort.

### Comparatori - Implementazione

Tutti i comparatori seguono lo standard POSIX:
- Ritornano < 0 se a < b
- Ritornano 0 se a == b
- Ritornano > 0 se a > b

Campo string: usa `strcmp()` standard library.

---


