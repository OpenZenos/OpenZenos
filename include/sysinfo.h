#ifndef sysinfo_c
#define sysinfo_c

#include <stdint.h>
#include <multiboot2.h>


void setGlobalMultibootInfo(struct multiboot_tag* info);
uint64_t memorySize(struct multiboot_tag* info);
uint8_t getFramebuffer(struct multiboot_tag* info, uint64_t* addr, uint32_t* width, uint32_t* height, uint32_t* bpp);


#endif