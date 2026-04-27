#include <idt.h>
#include <multiboot2.h>
#include <irq.h>
#include <display.h>
#include <sysinfo.h>

void kernel_main(uint64_t magic, uint64_t boot_info_addr) {
    clearScreen();

    if (magic != MULTIBOOT2_BOOTLOADER_MAGIC) {
        printf("ERROR: Bad magic 0x%llx\n", magic);
        for(;;) asm("hlt");
    }

    struct multiboot_tag* boot_tags = (struct multiboot_tag*)(boot_info_addr + 8);
    setGlobalMultibootInfo(boot_tags);

    printf("=== OpenZenos Kernel ===\n");
    printf("Boot info addr: 0x%llx\n", boot_info_addr);

    uint64_t total_ram = memorySize(boot_tags);
    printf("Total RAM: %llu MB\n", total_ram / (1024 * 1024));

    idt_init();
    irq_init();
    asm volatile ("sti");

    while(1) {
        uint64_t snapshot_of_the_time = timerms();
        uint64_t sec = snapshot_of_the_time / 1000;
        sec %= 60;
        uint64_t min = (snapshot_of_the_time / (1000 * 60)) % 60;
        uint64_t hour = (snapshot_of_the_time / (1000 * 60 * 60)) % 24;
        printf("\rUptime: %u%u:%u%u:%u%us", hour/10, hour%10, min/10, min%10, sec/10, sec%10);
    }
    for(;;) asm("hlt");
}