#include <sysinfo.h>
#include <multiboot2.h>
#include <stdint.h>

struct multiboot_tag* global_multiboot_info;

void setGlobalMultibootInfo(struct multiboot_tag* info) {
    global_multiboot_info = info;
}

uint64_t memorySize(struct multiboot_tag* info) {
    uint64_t total_ram = 0;
    struct multiboot_tag* tag = info;

    while (tag->type != MULTIBOOT_TAG_TYPE_END) {
        if (tag->type == MULTIBOOT_TAG_TYPE_MMAP) {
            struct multiboot_tag_mmap* mmap = (struct multiboot_tag_mmap*)tag;
            struct multiboot_mmap_entry* entry = mmap->entries;
            while ((uint8_t*)entry < (uint8_t*)tag + tag->size) {
                if (entry->type == MULTIBOOT_MEMORY_AVAILABLE)
                    total_ram += entry->len;
                entry = (struct multiboot_mmap_entry*)((uint8_t*)entry + mmap->entry_size);
            }
        }
        tag = (struct multiboot_tag*)((uint8_t*)tag + ((tag->size + 7) & ~7));
    }

    return total_ram;
}

uint8_t getFramebuffer(struct multiboot_tag* info, uint64_t* addr, uint32_t* width, uint32_t* height, uint32_t* bpp) {
    struct multiboot_tag* tag = info;

    while (tag->type != MULTIBOOT_TAG_TYPE_END) {
        if (tag->type == MULTIBOOT_TAG_TYPE_FRAMEBUFFER) {
            struct multiboot_tag_framebuffer_common* fb = (struct multiboot_tag_framebuffer_common*)tag;
            *addr = fb->framebuffer_addr;
            *width = fb->framebuffer_width;
            *height = fb->framebuffer_height;
            *bpp = fb->framebuffer_bpp;
            return 1;
        }
        tag = (struct multiboot_tag*)((uint8_t*)tag + ((tag->size + 7) & ~7));
    }

    return 0;
}