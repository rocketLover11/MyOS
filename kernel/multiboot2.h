#ifndef KERNEL_MULTIBOOT2_H
#define KERNEL_MULTIBOOT2_H

#include <stdint.h>

void mb2_parse(uint32_t mb2_info_addr);

#endif // KERNEL_MULTIBOOT2_H