#!/usr/bin/env bash

set -euo pipefail

script_dir="$(cd "$(dirname "$0")" && pwd)"
tutorial_dir="$(cd "$script_dir/.." && pwd)"
source_file="$tutorial_dir/exercise/tutorial.asm"
build_dir="$tutorial_dir/build"

mkdir -p "$build_dir"
cd "$tutorial_dir"

action="${1:-start}"
pid_file="$build_dir/qemu-debug.pid"
port="1234"

check_command() {
    command_name="$1"
    description="$2"

    if command_path="$(command -v "$command_name" 2>/dev/null)"; then
        printf 'OK   %-20s %s\n' "$description" "$command_path"
    else
        printf 'MISS %-20s command not found: %s\n' "$description" "$command_name" >&2
        return 1
    fi
}

check() {
    failed=0

    check_command nasm "NASM assembler" || failed=1
    check_command qemu-system-i386 "QEMU x86 emulator" || failed=1
    check_command lsof "Port-check utility" || failed=1

    if gdb_path="$("$script_dir/debug-gdb-wrapper.sh" --print-path 2>/dev/null)"; then
        printf 'OK   %-20s %s\n' "GNU debugger" "$gdb_path"
    else
        printf 'MISS %-20s %s\n' "GNU debugger" "gdb was not found" >&2
        failed=1
    fi

    if command -v code >/dev/null 2>&1; then
        if code --list-extensions 2>/dev/null | grep -qx 'webfreak.debug'; then
            printf 'OK   %-20s %s\n' "VS Code extension" "webfreak.debug"
        else
            printf 'WARN %-20s %s\n' "VS Code extension" "install webfreak.debug"
        fi
    else
        printf 'INFO %-20s %s\n' "VS Code extension" "verify webfreak.debug in the Extensions panel"
    fi

    if [ "$failed" -ne 0 ]; then
        echo
        echo "Install the missing software using docs/STUDENT_SETUP.md." >&2
        exit 1
    fi

    echo
    echo "All required command-line tools are available."
}

build() {
    nasm -f bin "$source_file" -o "$build_dir/tutorial.bin" -l "$build_dir/tutorial.lst"
    nasm -f elf32 -g -F dwarf "$source_file" -o "$build_dir/tutorial-debug.o"
    dd if=/dev/zero of="$build_dir/tutorial.img" bs=512 count=2880 status=none
    dd if="$build_dir/tutorial.bin" of="$build_dir/tutorial.img" conv=notrunc status=none
}

stop() {
    if [ -f "$pid_file" ]; then
        qemu_pid="$(cat "$pid_file")"
        if kill -0 "$qemu_pid" 2>/dev/null; then
            kill "$qemu_pid" 2>/dev/null || true
        fi
        rm -f "$pid_file"
    fi
}

start() {
    stop

    existing_pid="$(lsof -tiTCP:"$port" -sTCP:LISTEN 2>/dev/null || true)"
    if [ -n "$existing_pid" ]; then
        echo "TCP port $port is already in use by process $existing_pid." >&2
        echo "Stop the other debugger or run: ./scripts/debug-qemu-vscode.sh stop" >&2
        exit 1
    fi

    build
    rm -f "$build_dir/qemu-debug.log" "$build_dir/qemu_output.log"

    qemu-system-i386 \
        -drive file="$build_dir/tutorial.img",format=raw,if=floppy \
        -boot a -display none -S -gdb tcp::"$port" -no-reboot \
        -monitor none \
        -debugcon file:"$build_dir/qemu_output.log" \
        -global isa-debugcon.iobase=0xe9 \
        -pidfile "$pid_file" -daemonize

    for _ in $(seq 1 50); do
        if lsof -iTCP:"$port" -sTCP:LISTEN >/dev/null 2>&1; then
            echo "QEMU is paused and waiting for VS Code on localhost:$port."
            return
        fi
        sleep 0.1
    done

    echo "QEMU did not open GDB port $port." >&2
    stop
    exit 1
}

case "$action" in
    check)
        check
        ;;
    build)
        build
        ;;
    start)
        start
        ;;
    stop)
        stop
        ;;
    *)
        echo "Usage: $0 {check|build|start|stop}" >&2
        exit 2
        ;;
esac
