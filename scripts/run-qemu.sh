#!/usr/bin/env bash
set -euo pipefail

BUILD_DIR="build"
ESP_IMG="$BUILD_DIR/esp.img"

OVMF_CODE="${OVMF_CODE:-/usr/share/OVMF/OVMF_CODE_4M.fd}"
OVMF_VARS_TEMPLATE="${OVMF_VARS:-/usr/share/OVMF/OVMF_VARS_4M.fd}"
OVMF_VARS_LOCAL="$BUILD_DIR/OVMF_VARS.fd"
 
if [ ! -f "$ESP_IMG" ]; then
    echo "error: $ESP_IMG not found. Run scripts/build_iso.sh first." >&2
    exit 1
fi
 
if [ ! -f "$OVMF_CODE" ] || [ ! -f "$OVMF_VARS_TEMPLATE" ]; then
    echo "error: OVMF firmware not found at $OVMF_CODE / $OVMF_VARS_TEMPLATE" >&2
    echo "       install the 'ovmf' package, or set OVMF_CODE/OVMF_VARS env vars." >&2
    exit 1
fi

[ -f "$OVMF_VARS_LOCAL" ] || cp "$OVMF_VARS_TEMPLATE" "$OVMF_VARS_LOCAL"
 
qemu-system-x86_64 \
    -machine q35 \
    -m 256M \
    -drive if=pflash,format=raw,readonly=on,file="$OVMF_CODE" \
    -drive if=pflash,format=raw,file="$OVMF_VARS_LOCAL" \
    -drive if=ide,format=raw,file="$ESP_IMG" \
    -display none \
    -serial stdio \
    -no-reboot \
    -no-shutdown \
    "$@"
