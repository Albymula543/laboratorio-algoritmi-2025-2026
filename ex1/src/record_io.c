#include "../include/record_io.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static uint64_t read_uint64_le(FILE *file) {
    uint8_t bytes[8];
    if (fread(bytes, 1, 8, file) != 8) return 0;
    return ((uint64_t)bytes[0]) |
           ((uint64_t)bytes[1] << 8) |
           ((uint64_t)bytes[2] << 16) |
           ((uint64_t)bytes[3] << 24) |
           ((uint64_t)bytes[4] << 32) |
           ((uint64_t)bytes[5] << 40) |
           ((uint64_t)bytes[6] << 48) |
           ((uint64_t)bytes[7] << 56);
}

static int64_t read_int64_le(FILE *file) {
    return (int64_t)read_uint64_le(file);
}

static float read_float_le(FILE *file) {
    uint8_t bytes[4];
    if (fread(bytes, 1, 4, file) != 4) return 0.0f;
    uint32_t temp = ((uint32_t)bytes[0]) |
                    ((uint32_t)bytes[1] << 8) |
                    ((uint32_t)bytes[2] << 16) |
                    ((uint32_t)bytes[3] << 24);
    float result;
    memcpy(&result, &temp, sizeof(float));
    return result;
}

static void write_uint64_le(FILE *file, uint64_t value) {
    uint8_t bytes[8];
    bytes[0] = (uint8_t)(value & 0xFF);
    bytes[1] = (uint8_t)((value >> 8) & 0xFF);
    bytes[2] = (uint8_t)((value >> 16) & 0xFF);
    bytes[3] = (uint8_t)((value >> 24) & 0xFF);
    bytes[4] = (uint8_t)((value >> 32) & 0xFF);
    bytes[5] = (uint8_t)((value >> 40) & 0xFF);
    bytes[6] = (uint8_t)((value >> 48) & 0xFF);
    bytes[7] = (uint8_t)((value >> 56) & 0xFF);
    fwrite(bytes, 1, 8, file);
}

static void write_int64_le(FILE *file, int64_t value) {
    write_uint64_le(file, (uint64_t)value);
}

static void write_float_le(FILE *file, float value) {
    uint32_t temp;
    memcpy(&temp, &value, sizeof(float));
    uint8_t bytes[4];
    bytes[0] = (uint8_t)(temp & 0xFF);
    bytes[1] = (uint8_t)((temp >> 8) & 0xFF);
    bytes[2] = (uint8_t)((temp >> 16) & 0xFF);
    bytes[3] = (uint8_t)((temp >> 24) & 0xFF);
    fwrite(bytes, 1, 4, file);
}

int read_record(FILE *file, Record *record) {
    if (!file || !record) return -1;
    
    record->id = read_uint64_le(file);
    record->field1 = read_float_le(file);
    record->field2 = read_int64_le(file);
    
    if (fread(record->field3, 1, 16, file) != 16) {
        return feof(file) ? 0 : -1;
    }
    
    return 1;
}

int write_record(FILE *file, const Record *record) {
    if (!file || !record) return -1;
    
    write_uint64_le(file, record->id);
    write_float_le(file, record->field1);
    write_int64_le(file, record->field2);
    fwrite(record->field3, 1, 16, file);
    
    return 1;
}

int load_records_from_file(FILE *file, Record **records, size_t *count) {
    if (!file || !records || !count) return -1;
    
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    *count = file_size / RECORD_SIZE_BYTES;
    *records = (Record *)malloc((*count) * sizeof(Record));
    
    if (!*records) return -1;
    
    for (size_t i = 0; i < *count; i++) {
        if (read_record(file, &(*records)[i]) <= 0) {
            free(*records);
            *records = NULL;
            return -1;
        }
    }
    
    return 0;
}

int save_records_to_file(FILE *file, const Record *records, size_t count) {
    if (!file || !records) return -1;
    
    for (size_t i = 0; i < count; i++) {
        if (write_record(file, &records[i]) < 0) {
            return -1;
        }
    }
    
    return 0;
}

void print_record(const Record *record) {
    if (!record) return;
    printf("ID: %lu, Field1: %.2f, Field2: %ld, Field3: %s\n",
           record->id, record->field1, record->field2, record->field3);
}
