#include "../include/selectionsort.h"
#include "../include/utils.h"

void selectionsort(void *base, size_t nitems, size_t size, int (*compar)(const void *, const void *)){
    if(!base || nitems < 2 || size == 0 || !compar) return;
    
    char *array = (char*)base;
    
    for (size_t i = 0; i < nitems - 1; ++i) {
        size_t min_index = i;
        char *min_elem = array + min_index * size;
        
        for (size_t j = i + 1; j < nitems; ++j) {
            char *current = array + j * size;
            if (compar(current, min_elem) < 0) {
                min_index = j;
                min_elem = current;
            }
        }
        
        if (min_index != i) {
            swap(array + i * size, array + min_index * size, size);
        }
    }
}
