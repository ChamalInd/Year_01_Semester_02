#!/usr/bin/env bash
# Pure command-line QEMU + GDB debugging, no VSCode involved. Assembles
# exercise/tutorial.asm, boots it in QEMU with the CPU frozen (-S) and a GDB server on
# localhost:1234 (-s), then drops you into an ordinary interactive GDB
# session connected to it.
#
# Useful commands once you're at the "(gdb)" prompt:
#   break *0x7c00     set a breakpoint (see build/tutorial.lst offset + 0x7c00)
#   continue          run to the next breakpoint
#   stepi             step ONE real x86 instruction
#   info registers    show all registers
#   p/x $eip          show the current instruction address
#   shell less build/tutorial.lst  inspect NASM's 16-bit instruction listing
#   quit              exit gdb (also shuts down QEMU, see below)
#
# Requires: nasm, qemu, gdb   (macOS: brew install nasm qemu gdb)

set -euo pipefail

script_dir="$(cd "$(dirname "$0")" && pwd)"
tutorial_dir="$(cd "$script_dir/.." && pwd)"
source_file="$tutorial_dir/exercise/tutorial.asm"
build_dir="$tutorial_dir/build"

mkdir -p "$build_dir"
cd "$tutorial_dir"

nasm -f bin "$source_file" -o "$build_dir/tutorial.bin" -l "$build_dir/tutorial.lst"
dd if=/dev/zero of="$build_dir/tutorial.img" bs=512 count=2880 status=none
dd if="$build_dir/tutorial.bin" of="$build_dir/tutorial.img" conv=notrunc status=none

# Clean up any previous session (from this script or a VSCode debug
# session) still holding the gdbstub port.
if [ -f "$build_dir/qemu-debug.pid" ] && kill -0 "$(cat "$build_dir/qemu-debug.pid")" 2>/dev/null; then
    kill -9 "$(cat "$build_dir/qemu-debug.pid")" 2>/dev/null || true
fi
lsof -tiTCP:1234 -sTCP:LISTEN 2>/dev/null | xargs -r kill -9 2>/dev/null || true
rm -f "$build_dir/qemu-debug.pid" "$build_dir/qemu-debug.log" "$build_dir/qemu_output.log"
sleep 0.3

qemu-system-i386 -drive file="$build_dir/tutorial.img",format=raw,if=floppy \
    -boot a -display none -s -S -no-reboot \
    -monitor none \
    -debugcon file:"$build_dir/qemu_output.log" -global isa-debugcon.iobase=0xe9 \
    -pidfile "$build_dir/qemu-debug.pid" \
    > "$build_dir/qemu-debug.log" 2>&1 &

for _ in $(seq 1 50); do
    lsof -iTCP:1234 -sTCP:LISTEN >/dev/null 2>&1 && break
    sleep 0.1
done

cleanup() {
    if [ -f "$build_dir/qemu-debug.pid" ]; then
        kill -9 "$(cat "$build_dir/qemu-debug.pid")" 2>/dev/null || true
        rm -f "$build_dir/qemu-debug.pid"
    fi
}
trap cleanup EXIT

# No "file" command on purpose -- loading any local executable pins GDB to
# that file's architecture and makes it reject QEMU's own (correct)
# target description, which is what broke this in VSCode. Connecting bare
# lets GDB negotiate cleanly, then we switch to 16-bit mode ourselves.
"$script_dir/debug-gdb-wrapper.sh" -q \
    -ex "target remote localhost:1234" \
    -ex "set architecture i8086" \
    -ex "set disassembly-flavor intel"
