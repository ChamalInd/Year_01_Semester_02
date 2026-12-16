#!/usr/bin/env bash

set -euo pipefail

print_path=false
if [ "${1:-}" = "--print-path" ]; then
    print_path=true
    shift
fi

for candidate in \
    "$(command -v gdb 2>/dev/null || true)" \
    /opt/homebrew/bin/gdb \
    /usr/local/bin/gdb \
    /usr/bin/gdb; do
    if [ -n "$candidate" ] && [ -x "$candidate" ]; then
        if [ "$print_path" = true ]; then
            echo "$candidate"
            exit 0
        fi
        exec "$candidate" "$@"
    fi
done

echo "GDB was not found. See docs/STUDENT_SETUP.md for installation instructions." >&2
exit 127
