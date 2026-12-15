# 16-bit x86 QEMU and VS Code Debugging Tutorial

This tutorial teaches students how to install the x86 development tools, boot a 512-byte example program with QEMU, and debug it through GDB and Visual Studio Code.

This directory contains a small practice program solely for learning the common build and debugging workflow. 

Open **this `x86-qemu-tutorial` directory** as the VS Code workspace because VS Code reads `.vscode` from the workspace root.

## Folder Layout

```text
x86-qemu-tutorial/
├── .vscode/       VS Code launch, task, extension, and workspace settings
├── docs/          Student setup, boot diagrams, exercise, and output guides
├── exercise/      Practice x86 source plus clearly marked support code
├── scripts/       QEMU launchers and the portable GDB wrapper
└── build/         Generated binaries, images, symbols, listings, and logs
```

The `build/` directory is ignored by Git except for its placeholder. Students can rebuild everything from the committed source and scripts.

## Student Documentation

Follow these documents in order. Each guide has one purpose.

| Step | Document | Use it for |
| --- | --- | --- |
| 1 | [docs/STUDENT_SETUP.md](docs/STUDENT_SETUP.md) | Installing and verifying VS Code, NASM, QEMU, GDB, and extensions |
| 2 | [docs/BOOT_FLOW.md](docs/BOOT_FLOW.md) | Visualizing the QEMU boot process and understanding what breakpoints do |
| 3 | [docs/EXERCISE.md](docs/EXERCISE.md) | Building the tutorial program, setting breakpoints, stepping, and inspecting registers |
| 4 | [docs/PROGRAM_OUTPUT.md](docs/PROGRAM_OUTPUT.md) | Understanding and checking output from QEMU debug port `0xE9` |

Do not begin the exercise instructions until the setup check passes:

```sh
./scripts/debug-qemu-vscode.sh check
```

## Prepared Environment Quick Start

If the software is already installed:

```sh
./scripts/debug-qemu-vscode.sh check
./scripts/debug-qemu-vscode.sh build
```

Then open this directory in VS Code, select **QEMU Tutorial (16-bit x86)** in **Run and Debug**, and press `F5`.

## Tutorial Operation

The practice program uses these x86 register roles:

| Role | x86 register | Tutorial value |
| --- | --- | --- |
| First input | `CX` | `10` |
| Second input | `BX` | `20` |
| Result | `DX` | `30` after addition |

The BIOS loads the boot sector at physical address `0x7c00`. QEMU starts paused and exposes a GDB server on `localhost:1234`.

## Important Files

| File | Purpose |
| --- | --- |
| `exercise/tutorial.asm` | Practice program plus supplied boot/runtime support |
| `docs/BOOT_FLOW.md` | Boot, debugger, and breakpoint diagrams |
| `scripts/debug-qemu-vscode.sh` | Checks, builds, starts, and stops the VS Code QEMU session |
| `scripts/debug-gdb-wrapper.sh` | Locates GDB on macOS, Linux, or WSL |
| `.vscode/launch.json` | VS Code debugger configuration |
| `.vscode/tasks.json` | VS Code build and QEMU tasks |
| `build/tutorial.bin` | Generated boot-sector binary |
| `build/tutorial.img` | Generated bootable floppy image |
| `build/tutorial-debug.o` | Generated source-line symbols for GDB |
| `build/tutorial.lst` | Generated NASM report mapping source lines to offsets and machine bytes; not executed by QEMU |
| `build/qemu_output.log` | Generated tutorial output from debug port `0xE9` |
