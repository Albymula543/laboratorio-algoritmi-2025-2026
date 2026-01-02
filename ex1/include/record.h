#ifndef RECORD_H
#define RECORD_H

#include <stdint.h>

#define RECORD_SIZE_BYTES 36

typedef struct {
    uint64_t id;
    float field1;
    int64_t field2;
    char field3[16];
} Record;

#endif
