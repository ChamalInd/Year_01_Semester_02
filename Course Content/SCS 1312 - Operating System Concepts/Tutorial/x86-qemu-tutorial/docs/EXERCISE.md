# Exercise: Breakpoints and Instruction Stepping

This document contains the hands-on debugging exercise for the tutorial. Before starting, review the boot and breakpoint diagrams in [BOOT_FLOW.md](BOOT_FLOW.md). For software installation, use [STUDENT_SETUP.md](STUDENT_SETUP.md). For program output details, use [PROGRAM_OUTPUT.md](PROGRAM_OUTPUT.md).

## Learning Objectives

By the end of the exercise, you should be able to:

- boot a 16-bit x86 program in QEMU;
- connect GDB through VS Code;
- set source and address breakpoints;
- execute one instruction at a time;
- inspect x86 registers and flags; and
- explain the roles of the x86 registers used by the program.

## Register Mapping

| Role | x86 register | Expected value |
| --- | --- | --- |
| First input | `CX` | `10` |
| Second input | `BX` | `20` |
| Result | `DX` | `30` after the addition |

## Practice Code Boundary

Open `exercise/tutorial.asm` and locate these markers:

```asm
; BEGIN TUTORIAL X86 PROGRAM - OPERATIONS 0 THROUGH 4
...
; END TUTORIAL X86 PROGRAM
```

The code between those markers is the practice exercise. It performs five native x86 operations: load two values, add them, print the result, and halt. Its `tutorial_program` label is located at runtime address `0x7c0d`.

The following sections are supplied infrastructure and are not part of the practice operations:

- build configuration and `ORG 0x7c00`;
- real-mode segment and stack initialization;
- decimal conversion and output helpers;
- scratch buffer storage; and
- boot-sector padding and the `0x55AA` signature.

The support code must remain present because it makes the practice code bootable, printable, and debuggable.

## 1. Check and Build

From the `x86-qemu-tutorial` directory:

```sh
./scripts/debug-qemu-vscode.sh check
./scripts/debug-qemu-vscode.sh build
```

The build produces the boot sector, bootable image, address listing, and GDB symbols.

## 2. Start the VS Code Debugger

Refer to the [system and boot diagram](BOOT_FLOW.md#system-and-boot-diagram) while completing this section.

1. Open the complete `x86-qemu-tutorial` directory in VS Code.
2. Open `exercise/tutorial.asm`.
3. Open **Run and Debug**:
   - macOS: `Cmd-Shift-D`
   - Windows/Linux: `Ctrl-Shift-D`
4. Select **QEMU Tutorial (16-bit x86)**.
5. Press `F5`.

VS Code builds the tutorial program, starts QEMU, connects GDB, loads symbols at `0x7c00`, skips the supplied bootstrap, and stops at the first practice instruction in `tutorial_program` (`0x7c0d`).

## 3. Add Register Watches

VS Code already provides a **Watch** panel in the **Run and Debug** sidebar. Start the debugger and wait for it to stop at `tutorial_program`, then:

1. Expand **Watch**.
2. Click the **+** button.
3. Add these GDB expressions one at a time:

```text
$ax
$bx
$cx
$dx
$sp
$pc
$eflags
$ax + $bx
```

The `$` prefix tells GDB that the name is a CPU register. `$pc` is GDB's portable name for the current program counter; in this exercise it represents the current instruction address. `$ax + $bx` is a calculated watch expression and does not change either register.

Step through the practice instructions and observe the values change:

| After executing | Expected watched values |
| --- | --- |
| `mov cx, 10` | `$cx = 10` |
| `mov bx, 20` | `$bx = 20` and `$ax + $bx = 20` |
| `mov ax, cx` | `$ax = 10` and `$ax + $bx = 30` |
| `add ax, bx` | `$ax = 30` |
| `mov dx, ax` | `$dx = 30` |

Depending on the extension and value-format setting, VS Code may display register values in decimal or hexadecimal. For example, decimal `30` and hexadecimal `0x1e` are the same value. Watch expressions are normally remembered by VS Code for the workspace, but they are editor state rather than part of `launch.json`; each student may need to add them once.

## 4. Set Breakpoints

Wait until execution has stopped. Set a breakpoint by clicking the gutter beside an executable instruction or by placing the cursor on it and pressing `F9`.

Suggested breakpoint instructions:

```asm
mov cx, 10
mov bx, 20
add ax, bx
mov dx, ax
call print_dec
hlt
```

Do not set breakpoints on comments, blank lines, or labels.

Important runtime addresses:

| Address | Instruction | Meaning |
| --- | --- | --- |
| `0x7c00` | `cli` | Boot-sector entry |
| `0x7c0d` | `mov cx, 10` | Load the first input |
| `0x7c10` | `mov bx, 20` | Load the second input |
| `0x7c15` | `add ax, bx` | Calculate `10 + 20` |
| `0x7c17` | `mov dx, ax` | Store the result |
| `0x7c1b` | `call print_dec` | Begin output |
| `0x7c22` | `hlt` | Final halt |

These addresses come from the BIOS load address plus the instruction offset. For example, NASM lists `add ax, bx` at offset `0x15`:

```text
0x7c00 + 0x15 = 0x7c15
```

`build/tutorial.lst` is a generated NASM report containing source line numbers, binary offsets, encoded bytes, and assembly instructions. It is used only as a debugging reference; QEMU executes `build/tutorial.bin`.

See [How Students Find Breakpoint Addresses](BOOT_FLOW.md#how-students-find-breakpoint-addresses) for the full explanation using symbols, `tutorial.lst`, `ndisasm`, and GDB.

Address breakpoints can be entered in **Debug Console**:

```gdb
break tutorial_program
break *0x7c15
break *0x7c22
```

## 5. Demonstrate the Addition

Stop immediately before `add ax, bx` and inspect the registers:

```gdb
info registers ax bx cx dx eip
```

Expected state:

```text
AX  = 10
BX  = 20
CX  = 10
DX  = 0
EIP = 0x7c15
```

Execute exactly one CPU instruction:

```gdb
stepi
```

Inspect again:

```gdb
info registers ax bx cx dx eip eflags
```

Expected state:

```text
AX  = 30
DX  = 0
EIP = 0x7c17
```

Execute `mov dx, ax`:

```gdb
stepi
info registers ax dx eip
```

Expected state:

```text
AX  = 30
DX  = 30
EIP = 0x7c19
```

## 6. Use the VS Code Controls

| Action | Shortcut | Result |
| --- | --- | --- |
| Continue | `F5` | Run to the next breakpoint |
| Step Into | `F11` | Advance to the next assembly source instruction |
| Toggle breakpoint | `F9` | Add or remove a breakpoint |
| Stop | `Shift-F5` | Disconnect GDB and stop QEMU |

Use `stepi` in Debug Console when you must guarantee exactly one machine instruction.

## 7. Run to Completion

Continue to the breakpoint at `hlt`:

```gdb
continue
info registers ax bx cx dx eip
```

Expected values include `CX=10`, `BX=20`, `DX=30`, and `EIP=0x7c22`.

Check the program output using [PROGRAM_OUTPUT.md](PROGRAM_OUTPUT.md), then stop debugging with `Shift-F5`.

## Command-Line Alternative

Run:

```sh
./scripts/debug-qemu.sh
```

At the GDB prompt:

```gdb
break *0x7c00
continue
break *0x7c15
continue
info registers ax bx cx dx eip
stepi
info registers ax bx cx dx eip
stepi
info registers ax dx eip
break *0x7c22
continue
quit
```

## Exercise Troubleshooting

### Gutter breakpoint does not appear

1. Stop with `Shift-F5`.
2. Run **Developer: Reload Window**.
3. Start with `F5`.
4. Wait until execution stops at `tutorial_program`.
5. Put the cursor on an instruction and press `F9`.

The workspace already enables `debug.allowBreakpointsEverywhere`.

### Breakpoint is gray or unverified

Remove it and add it again after the debugger stops at `tutorial_program`. Confirm it is on an instruction, not a comment or label.

### Port 1234 is already in use

```sh
./scripts/debug-qemu-vscode.sh stop
```

Then start the debugger again.

### GDB says no executable was specified

This warning is expected because QEMU executes a raw boot sector. The separate `build/tutorial-debug.o` file supplies source lines and symbols.

### GDB shows an incorrect 32-bit disassembly

Some GDB versions decode real-mode instructions incorrectly in the disassembly view. Source stepping, breakpoints, and registers still work. Use:

```sh
ndisasm -b 16 -o 0x7c00 build/tutorial.bin | less
```

## Exercise Completion Checklist

- [ ] VS Code stops at `tutorial_program` (`0x7c0d`).
- [ ] A red breakpoint can be set on `add ax, bx`.
- [ ] Before the addition, `AX=10` and `BX=20`.
- [ ] After one `stepi`, `AX=30`.
- [ ] After the next `stepi`, `DX=30`.
- [ ] Execution reaches `hlt` at `0x7c22`.
- [ ] The expected output is verified using `PROGRAM_OUTPUT.md`.
