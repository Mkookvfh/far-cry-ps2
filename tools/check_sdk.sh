#!/bin/sh
# Checks that a PS2SDK installation is usable from this shell.
# Prints a Thai/English hint when something is missing.

fail() {
    printf 'FAILED: %s\n' "$1"
    printf '  ตรวจสอบ/See README.md: "การติดตั้ง SDK"\n'
    printf '  export PS2DEV=$HOME/ps2dev\n'
    printf '  export PS2SDK=$PS2DEV/ps2sdk\n'
    printf '  export PATH=$PS2DEV/ee/bin:$PS2DEV/bin:$PATH\n'
    exit 1
}

[ -n "$PS2SDK" ] || fail "PS2SDK is not set"
[ -d "$PS2SDK" ] || fail "PS2SDK directory not found: $PS2SDK"
[ -f "$PS2SDK/samples/Makefile.eeglobal" ] || fail "PS2SDK looks incomplete: $PS2SDK/samples/Makefile.eeglobal missing"

CC=mips64r5900el-ps2-elf-gcc
command -v "$CC" >/dev/null 2>&1 || fail "$CC not found in PATH"

printf 'PS2SDK   : %s\n' "$PS2SDK"
printf 'Compiler : %s\n' "$("$CC" --version | head -n 1)"
printf 'Libraries: %s\n' "$(ls "$PS2SDK/ee/lib" | wc -l) EE libraries"
printf 'OK\n'
