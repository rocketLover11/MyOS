#ifndef MULTIBOOT2_H
#define MULTIBOOT2_H

#include <stdint.h>

#define MB2_BOOT_MAGIC 0x36D76289

struct mb2_info {
    uint32_t total_size;
    uint32_t reserved;
};

struct mb2_tag {
    uint32_t type;
    uint32_t size;
};

#define MB2_TAG_TYPE_END 0
#define MB2_TAG_TYPE_CMDLINE 1
#define MB2_TAG_TYPE_BOOTLOADER 2
#define MB2_TAG_TYPE_MODULE 3
#define MB2_TAG_TYPE_BASIC_MEMINFO 4
#define MB2_TAG_TYPE_BOOTDEV 5
#define MB2_TAG_TYPE_MMAP 6
#define MB2_TAG_TYPE_FRAMEBUFFER 8

struct mb2_tag_basic_meminfo {
    uint32_t type;
    uint32_t size;
    uint32_t mem_lower;
    uint32_t mem_upper;
};

struct mb2_mmap_entry {
    uint64_t addr;
    uint64_t len;
    uint32_t type;
    uint32_t reserved;
};

struct mb2_tag_mmap {
    uint32_t type;
    uint32_t size;
    uint32_t entry_size;

    uint32_t entry_version;
    struct mb2_mmap_entry entries[];
};

#define MB2_MEM_AVAILABLE 1
#define MB2_MEM_RESERVED 2
#define MB2_MEM_ACPI_RECLAIMABLE 3
#define MB2_MEM_NVS 4
#define MB2_MEM_BADRAM 5

#endif // MULTIBOOT2_H