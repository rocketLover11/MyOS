#include "kernel/multiboot2.h"
#include "shared/multiboot2.h"
#include "drivers/serial/serial.h"

static const char *mmap_type_name(uint32_t type) {
    switch (type) {
    case MB2_MEM_AVAILABLE: return "available";
    case MB2_MEM_RESERVED: return "reserved";
    case MB2_MEM_ACPI_RECLAIMABLE: return "acpi reclaimable";
    case MB2_MEM_NVS: return "nvs";
    case MB2_MEM_BADRAM: return "bad ram";
    default: return "unknown";
    }
}

static void print_mmap_tag(const struct mb2_tag_mmap *mmap) {
    uint32_t entry_count =
        (mmap->size - (uint32_t)sizeof(struct mb2_tag_mmap))
        / mmap->entry_size;
    
    printf("[MB2] memory map: %u entries\n", entry_count);

    const uint8_t *entry_ptr = (const uint8_t*)mmap->entries;
    for (uint32_t i = 0; i < entry_count; i++) {
        const struct mb2_mmap_entry *entry =
            (const struct mb2_mmap_entry*)entry_ptr;
        
        uint32_t addr_lo = (uint32_t)(entry->addr & 0xFFFFFFFF);
        uint32_t len_lo = (uint32_t)(entry->len & 0xFFFFFFFF);

        printf(" [%u] addr=0x%x len=0x%x type=%u (%s)\n", i, addr_lo, len_lo, entry->type, mmap_type_name(entry->type));
        entry_ptr += mmap->entry_size;
    }
}

void mb2_parse(uint32_t mb2_info_addr) {
    const struct mb2_info *info =
        (const struct mb2_info*)(uintptr_t)mb2_info_addr;
    
    printf("[MB2] info struct at 0x%x, total_size=%u\n",
        mb2_info_addr, info->total_size);
    
    const uint8_t *ptr = (const uint8_t*)info + sizeof(struct mb2_info);

    const uint8_t *end = (const uint8_t*)info + info->total_size;

    while (ptr < end) {
        const struct mb2_tag *tag = (const struct mb2_tag*)ptr;

        if (tag->type == MB2_TAG_TYPE_END) break;

        switch (tag->type) {
        case MB2_TAG_TYPE_MMAP:
            print_mmap_tag((const struct mb2_tag_mmap*)tag);
            break;
        case MB2_TAG_TYPE_BASIC_MEMINFO: {
            const struct mb2_tag_basic_meminfo *mem =
                (const struct mb2_tag_basic_meminfo*)tag;
            
                printf("[MB2] basic meminfo: lower=%uKB upper=%uKB\n", mem->mem_lower, mem->mem_upper);
                break;
        }
        case MB2_TAG_TYPE_CMDLINE:
            printf("[MB2] cmdline: %s\n", (const char*)tag + sizeof(struct mb2_tag));
            break;
        case MB2_TAG_TYPE_BOOTLOADER:
            printf("[MB2] bootloader: %s\n", (const char*)tag + sizeof(struct mb2_tag));
            break;
        default:
            printf("[MB2] tag type=%u size=%u (unhandled)\n", tag->type, tag->size);
            break;
        }

        uint32_t advance = (tag->size + 7) & ~7u;
        ptr += advance;
    }

    printf("[MB2] done parsing tags\n");
}