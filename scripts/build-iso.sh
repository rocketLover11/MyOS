#!/usr/bin/env bash
set -euo pipefail

BUILD_DIR="build"
KERNEL_ELF="$BUILD_DIR/kernel.elf"
ESP_IMG="$BUILD_DIR/esp.img"
ESP_SIZE_MB=64
GRUB_CFG="grub.cfg"
STANDALONE_EFI="$BUILD_DIR/BOOTX64.EFI"
GRUB_MODULE_DIR="${GRUB_MODULE_DIR:-/usr/lib/grub/x86_64-efi}"

command -v grub-mkimage >/dev/null 2>&1 || {
    echo "error: grub-mkimage not found (install grub2-common / grub-efi-amd64-bin or equivalent)" >&2
    exit 1
}
command -v mformat >/dev/null 2>&1 || {
    echo "error: mtools not found (install the 'mtools' package)" >&2
    exit 1
}
if [ ! -d "$GRUB_MODULE_DIR" ]; then
    echo "error: GRUB module dir not found at $GRUB_MODULE_DIR" >&2
    echo "       find it with: dpkg -L grub-efi-amd64-bin | grep x86_64-efi" >&2
    echo "       then rerun with GRUB_MODULE_DIR=/correct/path ./scripts/build_iso.sh" >&2
    exit 1
fi

if [ ! -f "$KERNEL_ELF" ]; then
    echo "error: $KERNEL_ELF not found. Run 'make' first." >&2
    exit 1
fi

echo "  GEN     $STANDALONE_EFI"
grub-mkimage \
    -O x86_64-efi \
    -o "$STANDALONE_EFI" \
    -p /boot/grub \
    -d "$GRUB_MODULE_DIR" \
    multiboot2 normal fat part_gpt part_msdos configfile

echo "  IMG     $ESP_IMG (${ESP_SIZE_MB}MB FAT32)"
mkdir -p "$BUILD_DIR"
dd if=/dev/zero of="$ESP_IMG" bs=1M count="$ESP_SIZE_MB" status=none
mformat -i "$ESP_IMG" -F ::

echo "  COPY    -> /EFI/BOOT/BOOTX64.EFI, /boot/grub/grub.cfg, /kernel.elf"
mmd -i "$ESP_IMG" ::/EFI
mmd -i "$ESP_IMG" ::/EFI/BOOT
mmd -i "$ESP_IMG" ::/boot
mmd -i "$ESP_IMG" ::/boot/grub
mcopy -i "$ESP_IMG" "$STANDALONE_EFI" ::/EFI/BOOT/BOOTX64.EFI
mcopy -i "$ESP_IMG" "$GRUB_CFG" ::/boot/grub/grub.cfg
mcopy -i "$ESP_IMG" "$KERNEL_ELF" ::/kernel.elf

echo "done: $ESP_IMG"