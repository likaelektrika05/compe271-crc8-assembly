# CRC-8 Error Detection in C and IA-32 Assembly

**Class:** COMPE 271 – Computer Organization, San Diego State University
**Semester:** Spring 2025 (Final Project)

A program that uses a CRC-8 (Cyclic Redundancy Check) checksum to find errors in a message.
The C code handles the message, the random corruption and the output.
The CRC math itself is written by hand in IA-32 (x86, 32-bit) assembly.

## How it works

1. **Sender:** computes a CRC-8 checksum for the message `12 34 AB`.
2. **Channel:** randomly either keeps the message as is or flips one random bit.
3. **Receiver:** runs the same CRC on what it got and compares it to the checksum.
   - Match → `VALID`
   - No match → `INVALID` (error caught)

```
main()  →  crc_compute()  →  crc_asm (assembly)  →  checksum
```

### The CRC algorithm (in `crc.S`)

```
crc = 0
for each byte:
    crc = crc XOR byte
    repeat 8 times:
        shift crc left
        if the bit shifted out was 1:
            crc = crc XOR 0x07      # CRC-8 polynomial x^8 + x^2 + x + 1
return crc
```

The assembly function reads its arguments from the stack (`8(%ebp)` = data pointer,
`12(%ebp)` = length), saves and restores the registers it uses, and returns the result in `%eax`.

## Files

| File | What it is |
|------|------------|
| `main.c` | C driver: sender/receiver simulation, random bit flip, output |
| `crc.S` | CRC-8 in IA-32 assembly (AT&T syntax) |
| `Final.cbp` | Code::Blocks project file |
| `docs/Final_Project_Report.pdf` | Full project report (design, pseudocode, output, bugs) |

## Build and run

Made with Code::Blocks and GCC (MinGW, 32-bit) on Windows 11. Open `Final.cbp` in Code::Blocks and run it, or:

```
gcc -m32 main.c crc.S -o crc
./crc
```

> The assembly label is `_crc_asm` (leading underscore), which matches 32-bit Windows naming.
> On Linux, rename it to `crc_asm` in `crc.S`.

### Example output

```
Original Message (not changed): 12 34 AB
Given Checksum: 0x81
CRC says: VALID
```

```
Corrupted Message (random bit flipped): 12 36 AB
Given Checksum: 0x81
CRC says: INVALID
GOOD: Corrupted message was caught.
```

## What I learned

- How C calls assembly functions (cdecl calling convention, stack frames)
- Bitwise operations (XOR, shifts, carry flag) at the register level
- Debugging: the first version crashed because the assembly did not load its inputs from the stack

## Ideas for later

- Let the user type in the message or read it from a file
