#ifndef _DEVICE_H
#define _DEVICE_H
#include <stdint.h>

#define CHUNK_SIZE 512

#define DEVICE_MAX 512

typedef enum DEVICE_TYPE {
    DEVICE_TYPE_STORAGE
} DEVICE_TYPE;

typedef struct Device {
    char name[32];
    uint64_t size;
    uint64_t (*read)(uint64_t address, unsigned char chr);
    uint64_t (*write)(uint64_t address, unsigned char chr);
    uint64_t (*readchunk)(uint64_t chunk, uint64_t size, unsigned char* buffer);
    uint64_t (*writechunk)(uint64_t chunk, uint64_t size, const unsigned char* buffer);
    void (*unmount_operations)(void);
    uint8_t is_mounted;
    DEVICE_TYPE type;
    char buffer[4096];
} Device;
#endif