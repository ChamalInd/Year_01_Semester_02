# Boot and Breakpoint Flow

This document explains how the tutorial program boots inside QEMU and what happens when a breakpoint is reached. It is a conceptual reference; use [EXERCISE.md](EXERCISE.md) for the step-by-step lab.

Open Markdown Preview in VS Code to render the diagrams:

- macOS: `Cmd-Shift-V`
- Windows/Linux: `Ctrl-Shift-V`

## System and Boot Diagram

```mermaid
flowchart TD
    subgraph HOST["Host computer"]
        VS["VS Code<br/>source, gutter breakpoints, registers"]
        GDB["GDB<br/>debugger client"]
        LOG["build/qemu_output.log<br/>program output"]
    end

    subgraph VM["QEMU virtual x86 computer"]
        CPU["Virtual x86 CPU"]
        BIOS["BIOS reset code<br/>starts at physical 0xFFFF0"]
        DISK["Virtual floppy<br/>build/tutorial.img"]
        LOAD["BIOS loads first 512-byte sector<br/>into RAM at 0x7C00"]
        START["start at 0x7C00<br/>supplied real-mode setup"]
        BP1{{"Breakpoint: tutorial_program<br/>0x7C0D"}}
        PRACTICE["TUTORIAL X86 PROGRAM<br/>load values, add, print, halt"]
        BP2{{"Breakpoint: add ax, bx<br/>0x7C15"}}
        BP3{{"Breakpoint: hlt<br/>0x7C22"}}
        E9["QEMU debug I/O port 0xE9"]
    end

    VS <-->|"Native Debug protocol"| GDB
    GDB <-->|"remote debugging<br/>TCP localhost:1234"| CPU

    CPU -->|"reset"| BIOS
    DISK -->|"boot sector"| LOAD
    BIOS --> LOAD
    LOAD -->|"jump to loaded code"| START
    START -->|"bootstrap completes"| BP1
    BP1 -->|"Continue / F5"| PRACTICE
    PRACTICE --> BP2
    BP2 -->|"stepi executes ADD"| PRACTICE
    PRACTICE -->|"output helpers"| E9
    E9 --> LOG
    PRACTICE --> BP3

    classDef supplied fill:#e8eef7,stroke:#46637f,color:#17202a;
    classDef practice fill:#fff2cc,stroke:#b8860b,color:#3d3100;
    classDef breakpoint fill:#f8d7da,stroke:#b02a37,color:#58151c,stroke-width:2px;
    classDef host fill:#e2f0d9,stroke:#548235,color:#1f3613;

    class BIOS,DISK,LOAD,START,E9 supplied;
    class PRACTICE practice;
    class BP1,BP2,BP3 breakpoint;
    class VS,GDB,LOG host;
```

## Boot Sequence Explained

1. QEMU creates a virtual x86 CPU, memory, BIOS, and floppy drive.
2. The virtual CPU resets and begins executing BIOS code at physical address `0xFFFF0`.
3. The BIOS reads the first 512-byte sector from `build/tutorial.img`.
4. The BIOS copies that sector into RAM beginning at physical address `0x7c00`.
5. The BIOS jumps to `start` at `0x7c00`.
6. The supplied bootstrap initializes the segment registers and stack.
7. Execution reaches `tutorial_program` at `0x7c0d`.
8. The practice instructions calculate `10 + 20`, copy the result to `DX`, print `30`, and halt.

QEMU starts with `-S`, so the virtual CPU is initially frozen. GDB connects to QEMU on TCP port `1234`, installs the entry breakpoint, and continues through the BIOS until the practice code is reached.

## How Students Find Breakpoint Addresses

### Why the first address is `0x7c00`

For a legacy BIOS boot, the BIOS loads the first 512-byte boot sector into memory at physical address `0x7c00`, then transfers control there. This is why the first instruction in this tutorial program has runtime address `0x7c00`.

The assembly source also declares:

```asm
ORG 0x7c00
```

`ORG` tells NASM the address where the flat binary is expected to run. It does not load the program; the BIOS performs the load. It lets NASM calculate internal addresses consistently with that BIOS load location.

In real mode, a physical address is calculated from a segment and offset:

```text
physical address = segment * 16 + offset
```

For the common BIOS entry representation `0000:7c00`:

```text
0x0000 * 16 + 0x7c00 = 0x7c00
```

GDB uses the resulting physical address, so the entry breakpoint is:

```gdb
break *0x7c00
```

### Method 1: Use a symbol

This is the recommended method when symbols are loaded. The build creates `build/tutorial-debug.o`, and VS Code loads it at `0x7c00`.

```gdb
info address tutorial_program
break tutorial_program
```

GDB reports that `tutorial_program` is at `0x7c0d`. Students do not need to calculate the address manually when a label is available.

### Method 2: Add a listing offset to `0x7c00`

A `.lst` file is a NASM **assembly listing file**. It is a human-readable report that connects each source instruction to its binary offset and generated machine-code bytes. QEMU does not execute this file; QEMU executes `build/tutorial.bin`.

The build creates the listing with NASM's `-l` option:

```sh
nasm -f bin exercise/tutorial.asm \
  -o build/tutorial.bin \
  -l build/tutorial.lst
```

The supplied build script runs this command automatically. Build the tutorial program and open the listing:

```sh
./scripts/debug-qemu-vscode.sh build
less build/tutorial.lst
```

The listing shows a source line number, binary offset, machine-code bytes, and source instruction. For example:

```text
83  00000015  01D8  add ax, bx
```

| Listing field | Meaning |
| --- | --- |
| `83` | Line number in `exercise/tutorial.asm` |
| `00000015` | Byte offset from the beginning of `tutorial.bin` |
| `01D8` | Machine-code bytes generated for the instruction |
| `add ax, bx` | Original assembly instruction |

The offset is `0x15`. Add it to the BIOS load address:

```text
runtime address = boot load address + listing offset
runtime address = 0x7c00 + 0x0015
runtime address = 0x7c15
```

Therefore the address breakpoint is:

```gdb
break *0x7c15
```

Another example is `hlt`, which has listing offset `0x22`:

```text
0x7c00 + 0x22 = 0x7c22
```

The listing is regenerated whenever students run:

```sh
./scripts/debug-qemu-vscode.sh build
```

After editing `exercise/tutorial.asm`, always use the newly generated listing because adding or removing instructions can change later offsets.

### Method 3: Ask `ndisasm` to display runtime addresses

The `-o 0x7c00` option tells `ndisasm` to print addresses as if the binary begins at `0x7c00`:

```sh
ndisasm -b 16 -o 0x7c00 build/tutorial.bin | less
```

The output directly shows addresses such as:

```text
00007C15  01D8    add ax,bx
00007C22  F4      hlt
```

### Method 4: Ask GDB about a source line

While debugging, use the current source line number from `exercise/tutorial.asm`:

```gdb
info line exercise/tutorial.asm:83
```

GDB reports the address range for that source line. Source line numbers can move when comments or instructions are edited, so labels or the generated listing are usually more reliable for written lab instructions.

### Address rule to remember

```text
boot-sector runtime address = 0x7c00 + binary offset
```

This rule applies to this flat boot-sector binary. It should not be assumed for normal operating-system executables, which are loaded according to their executable format and operating-system loader.

## What a Breakpoint Means

A breakpoint identifies an instruction address where execution must pause. When the CPU reaches that address, the instruction at that address has **not executed yet**.

For example, at the breakpoint on `add ax, bx` at `0x7c15`:

```text
AX = 10    BX = 20    DX = 0    EIP = 0x7c15
```

These are the inputs to the addition. After one `stepi`:

```text
AX = 30    BX = 20    DX = 0    EIP = 0x7c17
```

The addition has now executed, and `EIP` points to the next instruction, `mov dx, ax`.

## Breakpoint State Diagram

```mermaid
flowchart TD
    RUN["CPU is running"] --> FETCH["Next instruction address is in EIP"]
    FETCH --> CHECK{"Does EIP match<br/>a breakpoint address?"}
    CHECK -->|"No"| EXEC["Execute the instruction"]
    EXEC --> NEXT["Advance EIP"]
    NEXT --> FETCH

    CHECK -->|"Yes"| PAUSE["Pause before executing<br/>the instruction"]
    PAUSE --> REPORT["QEMU reports the stop to GDB"]
    REPORT --> UI["VS Code highlights the line<br/>and refreshes registers"]
    UI --> ACTION{"Student action"}

    ACTION -->|"Inspect"| INSPECT["Read registers, flags,<br/>memory, and EIP"]
    INSPECT --> ACTION
    ACTION -->|"stepi / instruction step"| ONE["Execute exactly one<br/>CPU instruction"]
    ONE --> PAUSE
    ACTION -->|"Continue / F5"| RUN

    classDef running fill:#d9ead3,stroke:#38761d,color:#17360d;
    classDef stopped fill:#f4cccc,stroke:#990000,color:#4c0000,stroke-width:2px;
    classDef inspect fill:#d9eaf7,stroke:#3d85c6,color:#12344d;

    class RUN,FETCH,CHECK,EXEC,NEXT,ONE running;
    class PAUSE,REPORT stopped;
    class UI,ACTION,INSPECT inspect;
```

## Breakpoints Used in This Exercise

| Breakpoint | Address | Stops before | What students should observe |
| --- | --- | --- | --- |
| Tutorial entry | `0x7c0d` | `mov cx, 10` | Supplied bootstrap is complete; practice code is about to begin |
| Addition | `0x7c15` | `add ax, bx` | `AX=10`, `BX=20`, `DX=0` |
| Accumulator copy | `0x7c17` | `mov dx, ax` | `AX=30`, but `DX` is still `0` |
| Output | `0x7c1b` | `call print_dec` | `DX=30`; output has not been written yet |
| Halt | `0x7c22` | `hlt` | Output is complete and `DX=30` |

## Continue Versus Step

```mermaid
flowchart LR
    STOP["Paused at breakpoint"] --> C["Continue / F5"]
    STOP --> S["stepi"]
    C --> CRESULT["Run many instructions<br/>until the next breakpoint"]
    S --> SRESULT["Run one CPU instruction<br/>then pause again"]

    classDef breakpoint fill:#f8d7da,stroke:#b02a37,color:#58151c;
    classDef continue fill:#d9ead3,stroke:#38761d,color:#17360d;
    classDef step fill:#d9eaf7,stroke:#3d85c6,color:#12344d;
    class STOP breakpoint;
    class C,CRESULT continue;
    class S,SRESULT step;
```

- Use **Continue (`F5`)** to move between planned checkpoints.
- Use **`stepi`** to demonstrate the effect of one machine instruction.
- Inspect registers before and after `stepi` to explain what that instruction changed.

## Output Path

The `out dx, al` instruction sends characters to QEMU debug port `0xE9`, which QEMU writes to `build/qemu_output.log`. See [PROGRAM_OUTPUT.md](PROGRAM_OUTPUT.md) for the output explanation.
