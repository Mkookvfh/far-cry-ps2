#!/bin/sh
# Packages blood-island.elf into a PS2 bootable ISO image.
#
# ISO 9660 level 1 is used so the boot file name stays 8.3 safe, which is
# what the PS2 CD/DVD loader expects.
set -e

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT"

ELF=blood-island.elf
[ -f "$ELF" ] || {
    echo "error: $ELF not found - run 'make' first"
    exit 1
}

OUT_DIR="$ROOT/build"
STAGE="$OUT_DIR/iso-stage"
ISO="$OUT_DIR/blood-island.iso"

mkdir -p "$OUT_DIR"
rm -rf "$STAGE"
mkdir -p "$STAGE"

cp "$ELF" "$STAGE/BLOODISL.ELF"
printf 'BOOT2 = cdrom0:\\BLOODISL.ELF;1\r\nVER = 1.00\r\nVMODE = NTSC\r\n' \
    > "$STAGE/SYSTEM.CNF"

rm -f "$ISO"

if command -v xorriso >/dev/null 2>&1; then
    xorriso -as mkisofs -quiet -o "$ISO" -V BLOOD_ISLAND -iso-level 1 "$STAGE"
elif command -v genisoimage >/dev/null 2>&1; then
    genisoimage -quiet -o "$ISO" -V BLOOD_ISLAND -iso-level 1 "$STAGE"
elif command -v mkisofs >/dev/null 2>&1; then
    mkisofs -quiet -o "$ISO" -V BLOOD_ISLAND -iso-level 1 "$STAGE"
elif command -v python3 >/dev/null 2>&1 && python3 -c 'import pycdlib' >/dev/null 2>&1; then
    python3 tools/mkiso_pycdlib.py "$STAGE" "$ISO" \
        "/BLOODISL.ELF;1=$STAGE/BLOODISL.ELF" \
        "/SYSTEM.CNF;1=$STAGE/SYSTEM.CNF"
else
    echo "error: install xorriso, genisoimage or mkisofs (or 'pip install pycdlib') to build the ISO"
    exit 1
fi

rm -rf "$STAGE"
ls -lh "$ISO"
