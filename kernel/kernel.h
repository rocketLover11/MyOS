#ifndef KERNEL_H
#define KERNEL_H

#include <stdint.h>

#define MB2_BOOT_MAGIC 0x36D76289

void kmain(uint32_t magic, uint32_t mb2_info);

#endif // KERNEL_H