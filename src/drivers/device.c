#include <device.h>
#include <string.h>

Device devices[DEVICE_MAX] = {0};

int64_t MountDevice(void) {
    for (int i = 0; i < DEVICE_MAX; i++) {
        if (!devices[i].is_mounted) {
            devices[i].is_mounted = 1;
            return i;
        }
    }
    return -1;
}

int64_t UnmountDevice(int64_t id) {
    if (id < 0 || id >= DEVICE_MAX || !devices[id].is_mounted)
        return -1;

    if (devices[id].unmount_operations)
        devices[id].unmount_operations();

    devices[id].is_mounted = 0;
    memset(&devices[id], 0, sizeof(Device));
    return 0;
}

Device* GetDevice(int64_t id) {
    if (id < 0 || id >= DEVICE_MAX || !devices[id].is_mounted)
        return NULL;
    return &devices[id];
}

int64_t ReadByte(int64_t id, uint64_t address, unsigned char chr) {
    Device* dev = GetDevice(id);
    if (!dev || !dev->read) return -1;
    return dev->read(address, chr);
}

int64_t WriteByte(int64_t id, uint64_t address, unsigned char chr) {
    Device* dev = GetDevice(id);
    if (!dev || !dev->write) return -1;
    return dev->write(address, chr);
}

int64_t ReadChunk(int64_t id, uint64_t chunk, uint64_t size, unsigned char* buffer) {
    Device* dev = GetDevice(id);
    if (!dev) return -1;

    if (dev->readchunk) {
        return dev->readchunk(chunk, size, buffer);
    } else if (dev->read) {
        uint64_t base = chunk * CHUNK_SIZE;
        uint64_t limit = (size < CHUNK_SIZE) ? size : CHUNK_SIZE;
        for (uint64_t i = 0; i < limit; i++) {
            int64_t ret = dev->read(base + i, 0);
            if (ret < 0) return -1;
            buffer[i] = (unsigned char)ret;
        }
        return 0;
    }
    return -1;
}

int64_t WriteChunk(int64_t id, uint64_t chunk, uint64_t size, unsigned char* buffer) {
    Device* dev = GetDevice(id);
    if (!dev) return -1;

    if (dev->writechunk) {
        return dev->writechunk(chunk, size, buffer);
    } else if (dev->write) {
        uint64_t base = chunk * CHUNK_SIZE;
        uint64_t limit = (size < CHUNK_SIZE) ? size : CHUNK_SIZE;
        for (uint64_t i = 0; i < limit; i++) {
            int64_t ret = dev->write(base + i, buffer[i]);
            if (ret < 0) return -1;
        }
        return 0;
    }
    return -1;
}

int64_t GetDeviceSize(int64_t id) {
    Device* dev = GetDevice(id);
    if (!dev) return -1;
    return dev->size;
}