# Program Output

This document explains only how the tutorial program produces and captures output. For installation, use [STUDENT_SETUP.md](STUDENT_SETUP.md). For breakpoints and stepping, use [EXERCISE.md](EXERCISE.md).

## Output Path

The tutorial program writes to QEMU's debug console I/O port `0xE9`. This is a simple emulator debugging mechanism.

The output path is:

```text
exercise/tutorial.asm OUT instruction
        -> I/O port 0xE9
        -> QEMU isa-debugcon device
        -> build/qemu_output.log
```

The QEMU configuration responsible for capture is:

```sh
-debugcon file:build/qemu_output.log
-global isa-debugcon.iobase=0xe9
```

## Expected Output

The program calculates `10 + 20` and prints:

```text
30
```

It then writes carriage return and line feed characters. The complete byte sequence is:

```text
33 30 0d 0a
```

Here `0x33` is ASCII `3`, `0x30` is ASCII `0`, `0x0d` is carriage return, and `0x0a` is line feed.

## View Output in VS Code

Continue until the program reaches `hlt`, then enter this in **Debug Console**:

```gdb
shell cat build/qemu_output.log
```

Expected display:

```text
30
```

## View Output from a Terminal

While the debugger is running or after it reaches `hlt`:

```sh
cat build/qemu_output.log
```

To inspect the exact bytes:

```sh
od -An -tx1 build/qemu_output.log
```

Expected bytes:

```text
33 30 0d 0a
```

## Relevant Assembly Code

The output functions are supplied runtime support, not part of the practice operations. The tutorial's print operation calls these helpers so its result can be observed.

The output routine loads debug port `0xE9` into `DX` and writes the character in `AL`:

```asm
debug_putc:
    push dx
    mov dx, 0xE9
    out dx, al
    pop dx
    ret
```

`print_dec` converts the binary value `30` into the ASCII characters `3` and `0`. `print_newline` adds `0x0d` and `0x0a`.

## Output Troubleshooting

### `build/qemu_output.log` is empty

The program has not executed the output routine yet. Continue past `call print_dec` at address `0x7c1b`, or continue to `hlt` at `0x7c22`.

### `build/qemu_output.log` does not exist

Start the tutorial with one of the supplied QEMU scripts. They create the output file when QEMU starts.

### Terminal output contains an unusual line ending

The program intentionally writes the CR-LF pair (`0x0d 0x0a`). Verify with `od` if necessary.
