#include "../include/utils.h"
#include <string.h>
#include <stdlib.h>

void swap(void* a, void* b, size_t size){
    char temp[size];
    memcpy(temp, a, size);
    memcpy(a, b, size);
    memcpy(b, temp, size);
}

void median_of_three(void *base, size_t low, size_t high, size_t size,
                     int (*compar)(const void *, const void *)) {
    size_t mid = (low + high) / 2;
    
    char* lowElement = (char*) base + low * size;
    char* midElement = (char*) base + mid * size;
    char* highElement = (char*) base + high * size;
    
    if(compar(lowElement, midElement) > 0) swap(lowElement, midElement, size);
    if(compar(lowElement, highElement) > 0) swap(lowElement, highElement, size);
    if(compar(midElement, highElement) > 0) swap(midElement, highElement, size);
    
    swap(lowElement, midElement, size);
}

size_t partition(void *base, size_t low, size_t high, size_t size,
                 int (*compar)(const void *, const void *)) {
    median_of_three(base, low, high, size, compar);
    size_t i = low;
    char* pivotElement = (char*)base + low * size;
    char* currElement;
    
    for (size_t j = low + 1; j <= high; j++) {
        currElement = (char*)base + j * size;
        if(compar(currElement, pivotElement) <= 0){
            i++;
            swap((char*)base + i * size, currElement, size);
        }
    }
    
    swap(pivotElement, (char*)base + i * size, size);
    return i;
}
