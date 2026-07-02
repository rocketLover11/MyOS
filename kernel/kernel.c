#include "kernel/kernel.h"
#include "drivers/serial/serial.h"
#include "kernel/multiboot2.h"
#include "shared/multiboot2.h"

static void hang(void) {
    printf("[KERNEL]: halting...\n");
    for (;;) {
        __asm__ volatile ("cli; hlt");
    }
}

void kmain(uint32_t magic, uint32_t mb2_info) {
    serial_init();
    
    printf("[KERNEL]: booted.\n");

    if (magic != MB2_BOOT_MAGIC) {
        printf("[KERNEL]: PANIC - invalid multiboot2 magic!\n");
        hang();
    }
    printf("[KERNEL]: multiboot2 magic: OK\n");

    mb2_parse(mb2_info);

    hang();
}