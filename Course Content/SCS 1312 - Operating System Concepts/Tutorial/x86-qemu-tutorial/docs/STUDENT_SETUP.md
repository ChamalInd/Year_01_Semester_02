# Student Environment Setup

This document is only for installing and verifying the lab environment. Complete it before the debugging exercise or any numbered assignment.

After this setup passes, continue with [EXERCISE.md](EXERCISE.md).

## Required Software

| Software | Purpose |
| --- | --- |
| Visual Studio Code | Editor and graphical debugger interface |
| Native Debug extension | Connects VS Code to GDB |
| NASM | Assembles 16-bit x86 source code |
| QEMU | Emulates the x86 computer |
| GDB | Controls breakpoints, stepping, and registers |
| `lsof` | Checks QEMU's debug port |

Use only the operating-system section that applies to your computer.

## macOS

### Install command-line tools

Open Terminal:

```sh
xcode-select --install
```

If they are already installed, macOS reports that no installation is necessary.

### Install Homebrew

If `brew` is unavailable, follow <https://brew.sh/>. Close and reopen Terminal after installing it.

```sh
brew --version
```

### Install NASM, QEMU, and GDB

```sh
brew update
brew install nasm qemu gdb
```

macOS already includes `lsof`.

### Install Visual Studio Code

Download VS Code from <https://code.visualstudio.com/download>, open the `.dmg`, and drag **Visual Studio Code.app** into **Applications**.

Optional: in VS Code, press `Cmd-Shift-P` and run **Shell Command: Install 'code' command in PATH**.

## Ubuntu or Debian

```sh
sudo apt update
sudo apt install -y nasm qemu-system-x86 gdb lsof
```

If `qemu-system-x86` is unavailable on your distribution:

```sh
sudo apt install -y qemu-system
```

Install VS Code from <https://code.visualstudio.com/download> or follow <https://code.visualstudio.com/docs/setup/linux>.

## Windows with WSL 2

Use WSL 2 with Ubuntu. The supplied scripts require Bash and are not intended for native PowerShell or Command Prompt.

### Install WSL and Ubuntu

Open PowerShell as Administrator:

```powershell
wsl --install -d Ubuntu
```

Restart Windows if requested, then open Ubuntu and create your Linux account.

### Install tools inside Ubuntu

```sh
sudo apt update
sudo apt install -y nasm qemu-system-x86 gdb lsof
```

### Install VS Code WSL support

1. Install Windows VS Code from <https://code.visualstudio.com/download>.
2. Install Microsoft's **WSL** extension (`ms-vscode-remote.remote-wsl`).
3. Open an Ubuntu terminal and change to the tutorial directory.
4. Run `code .`.
5. Confirm the lower-left corner of VS Code says **WSL: Ubuntu**.

See <https://code.visualstudio.com/docs/remote/wsl-tutorial> for Microsoft's WSL guide.

## Install the VS Code Debugger Extension

In VS Code:

1. Open **Extensions** with `Cmd-Shift-X` on macOS or `Ctrl-Shift-X` on Windows/Linux.
2. Search for `webfreak.debug`.
3. Install **Native Debug** by WebFreak.
4. If using WSL, install it in the **WSL: Ubuntu** environment.

If the `code` command is available:

```sh
code --install-extension webfreak.debug
```

## Verify the Environment

Open a terminal in the `x86-qemu-tutorial` directory.

Restore script permissions if the files were copied without them:

```sh
chmod +x scripts/debug-qemu-vscode.sh scripts/debug-gdb-wrapper.sh
```

Run:

```sh
./scripts/debug-qemu-vscode.sh check
```

Expected checks:

```text
OK   NASM assembler
OK   QEMU x86 emulator
OK   Port-check utility
OK   GNU debugger
```

The checker may ask you to verify the Native Debug extension manually when the `code` command is not in the terminal `PATH`.

## Environment Troubleshooting

### A command is missing

Repeat the installation commands for your operating system, close the terminal, open a new one, and run the check again.

### VS Code cannot find GDB

Run:

```sh
./scripts/debug-gdb-wrapper.sh --print-path
```

It should print a GDB path. If it does not, reinstall GDB.

### Native Debug is missing

Install extension ID `webfreak.debug`, then run **Developer: Reload Window** from the VS Code Command Palette.

### WSL tools were installed on Windows instead of Ubuntu

Open an Ubuntu terminal and install NASM, QEMU, GDB, and `lsof` there. The VS Code lower-left corner must show **WSL: Ubuntu**.

## Setup Completion Checklist

- [ ] `./scripts/debug-qemu-vscode.sh check` reports all command-line tools as available.
- [ ] VS Code opens the complete `x86-qemu-tutorial` directory.
- [ ] Native Debug (`webfreak.debug`) is installed in the current VS Code environment.
- [ ] **QEMU Tutorial (16-bit x86)** appears in the Run and Debug menu.

Environment setup is now complete. Continue with [EXERCISE.md](EXERCISE.md).
