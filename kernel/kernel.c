#include "kernel.h"
#include "drivers/serial/serial.h"

void kmain(uint32_t magic, uint32_t mb2_info) {
    serial_init();
    
    printf("[KERNEL]: booted.\n");
    
    if (magic != MB2_BOOT_MAGIC) {
        printf("[KERNEL]: PANIC - invalid multiboot2 magic!\n");
        for (;;) {
            __asm__ volatile ("cli; hlt");
        }
    }
    printf("[KERNEL]: multiboot2 magic: OK\n");

    (void)mb2_info;

    printf("[KERNEL]: halting...\n");

    for (;;) {
        __asm__ volatile ("cli; hlt");
    }
}