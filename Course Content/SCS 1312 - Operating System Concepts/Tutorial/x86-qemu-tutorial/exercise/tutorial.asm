; tutorial.asm -- 16-bit real-mode x86 boot-sector debugging tutorial
;
; Tutorial x86 operations:
;   0 load 10 into CX
;   1 load 20 into BX
;   2 add the values
;   3 print the result
;   4 halt
;
; This assembles into a 512-byte boot sector (BIOS boot signature 0x55AA)
; that runs directly on an x86 CPU emulated by QEMU, with no operating system
; underneath. Output is written to QEMU's port 0xE9 debug console
; (the standard "E9 hack" many bare-metal/bootloader projects use) instead
; of the screen, so it can be captured headlessly into a log file.
;
; Register roles:
;   CX -> first input value
;   BX -> second input value
;   DX -> result
;
; File organization:
;   1. Build configuration             supplied infrastructure
;   2. Real-mode machine setup         supplied infrastructure
;   3. TUTORIAL X86 PROGRAM            hands-on practice code
;   4. Output/runtime helper routines  supplied infrastructure
;   5. Data and boot-sector metadata   supplied infrastructure
;
; Students should focus on the code between BEGIN TUTORIAL X86 PROGRAM and
; END TUTORIAL X86 PROGRAM. The other sections make the code bootable and
; observable.

; ============================================================================
; 1. BUILD CONFIGURATION - SUPPORT CODE
; ============================================================================

BITS 16
%ifidn __OUTPUT_FORMAT__, bin
ORG 0x7c00                    ; BIOS loads the boot sector at physical 0x7c00;
                              ; use that origin when calculating label addresses
%endif

; ============================================================================
; 2. REAL-MODE MACHINE SETUP - SUPPORT CODE
; ============================================================================

start:
    cli                         ; disable interrupts while we set up the stack --
                                ; an interrupt firing mid-setup, with SS:SP only
                                ; half-updated, would crash

    xor ax, ax                 ; ax = 0 (cheaper than "mov ax, 0")
    mov ds, ax                 ; DS (Data Segment) = 0 -- segment registers can't
                                ; be loaded with an immediate directly on x86, so
                                ; we zero ax once and copy it into each one
    mov es, ax                 ; ES (Extra Segment) = 0 -- unused by this program,
                                ; zeroed anyway since real mode never guarantees
                                ; segment registers start at a known value
    mov ss, ax                 ; SS (Stack Segment) = 0, so stack addresses are
                                ; computed as SS:SP with SS=0 (flat addressing)

    mov sp, 0x7c00              ; SP = 0x7c00: start the stack right at our own
                                ; load address. The stack grows DOWNWARD (toward
                                ; lower addresses) from SP, so it grows into the
                                ; free memory below us instead of colliding with
                                ; our own code, which occupies 0x7c00 and upward

    sti                         ; re-enable interrupts -- SS:SP is a consistent
                                ; pair again now, safe for an interrupt to use

; ############################################################################
; BEGIN TUTORIAL X86 PROGRAM - OPERATIONS 0 THROUGH 4
; ############################################################################

tutorial_program:
    ; 0: load the first input value
    mov cx, 10                 ; load the immediate value 10 into cx

    ; 1: load the second input value
    mov bx, 20                 ; load the immediate value 20 into bx

    ; 2: add the two input values
    mov ax, cx                 ; copy the first value into a destination register
    add ax, bx                 ; add the second value; x86 has no 3-operand add,
                                ; so this overwrites ax with the sum and updates
                                ; the flags register: ZF, SF, CF, OF, PF, AF)
    mov dx, ax                 ; preserve the result in dx

    ; 3: print the result
    mov ax, dx                 ; print_dec receives its value in ax
    call print_dec              ; print ax (30) as decimal digits
    call print_newline          ; print a trailing CR LF ("\r\n")

    ; 4: halt
    cli                         ; disable interrupts -- nothing should wake this
                                ; CPU up again, so make sure nothing can
.hang:
    hlt                         ; stop the CPU until the next interrupt (there
                                ; won't be one, since we just disabled them --
                                ; on real hardware this is a true, permanent
                                ; idle state, not a busy-wait)
    jmp .hang                   ; belt-and-suspenders: some CPUs/emulators can
                                ; resume after hlt on a non-maskable interrupt;
                                ; jump straight back to hlt if that ever happens

tutorial_program_end:

; ############################################################################
; END TUTORIAL X86 PROGRAM
; ############################################################################

; ============================================================================
; 4. OUTPUT/RUNTIME HELPERS - SUPPORT CODE
; ============================================================================

; -----------------------------------------------------------------------------
; print_dec: print the unsigned 16-bit value in AX as decimal digits,
; via debug_putc (QEMU's port 0xE9 debug console).
;
; There's no single x86 instruction that converts a binary number to
; decimal text, so this does it the standard way: repeatedly divide by
; 10, turning each remainder into a digit, starting from the ones place
; -- which is why the digits come out in reverse order and have to be
; built into the buffer back-to-front.
; -----------------------------------------------------------------------------
print_dec:
    pusha                       ; save all registers -- this routine uses
                                ; ax, bx, dx, di as scratch space and
                                ; shouldn't disturb the caller's values

    mov di, buffer + 6          ; di = one past the last usable byte of the
                                ; 8-byte buffer (a 16-bit value is at most 5
                                ; digits, so 6 leaves room to spare)
    mov byte [di], 0            ; null-terminate the string at that end
    mov bx, 10                  ; bx = 10, the divisor for extracting digits

.next_digit:
    xor dx, dx                  ; dx:ax is the 32-bit dividend "div" expects;
                                ; zero the top half since our value fits in ax
    div bx                      ; ax = ax / 10, dx = ax % 10 (the next digit)
    add dl, '0'                 ; convert the digit 0-9 into its ASCII code
    dec di                      ; move the buffer pointer one byte earlier...
    mov [di], dl                ; ...and store the digit there (building the
                                ; string back-to-front, ones digit first)
    test ax, ax                 ; any quotient left to convert?
    jnz .next_digit              ; if so, extract the next digit

.print_loop:
    mov al, [di]                ; al = next character in the buffer
    cmp al, 0                   ; hit the null terminator?
    je .done
    call debug_putc              ; print this character
    inc di                      ; advance to the next one
    jmp .print_loop
.done:
    popa                        ; restore the caller's registers
    ret

; print_newline: print a CR LF ("\r\n") line ending.
print_newline:
    pusha
    mov al, 0x0d                ; carriage return
    call debug_putc
    mov al, 0x0a                ; line feed
    call debug_putc
    popa
    ret

; debug_putc: write the single character in AL to QEMU's port 0xE9
; debug console (the "E9 hack") -- whatever is written there is echoed
; straight to the emulator's own stdout/log, which is how this program's
; output gets captured without needing a screen.
debug_putc:
    push dx                     ; save dx -- caller may still need it
    mov dx, 0xE9                ; the debug console's I/O port number
    out dx, al                  ; write the character (out = write to an
                                ; I/O port, as opposed to memory)
    pop dx                      ; restore dx
    ret

; ============================================================================
; 5. DATA AND BOOT-SECTOR METADATA - SUPPORT CODE
; ============================================================================

; Scratch space print_dec uses to build the digit string. 8 bytes is more
; than the 5 digits + terminator a 16-bit value ever needs.
buffer: times 8 db 0

; Pad the rest of the 512-byte sector with zeros, then finish with the
; BIOS boot signature 0x55AA in the last two bytes -- without this exact
; signature at offset 510-511, the BIOS won't recognize this as a
; bootable sector at all and will refuse to run it.
%ifidn __OUTPUT_FORMAT__, bin
times 510 - ($ - $$) db 0
dw 0xAA55
%endif
