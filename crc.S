#add so it can be wrong.


.globl _crc_asm
.text

_crc_asm:
    #Save the old base pointer and set up a new one. This helps the function keep track of its stuff
    push   %ebp
    mov    %esp, %ebp

    #saving registers so nothing important gets overwritten
    push   %esi
    push   %edi
    push   %ebx
    push   %ecx
    push   %edx

    #get arguments from stack/inputs from c
    mov    8(%ebp), %esi     # %esi = pointer to data (uint8_t*)
    mov    12(%ebp), %ecx    # %ecx = length (int)

    xor    %eax, %eax        #starting the CRC result at 0
    xor    %edi, %edi        #Clear temp register

    #If the length is zero, skip everything and return 0
    cmp    $0, %ecx
    je     done_crc

next_byte:
    movzbl (%esi), %ebx      # Load byte from [esi] into %ebx (clear upper bits)
    xor    %al, %bl          # XOR with current CRC value
    mov    %bl, %al          # Store back into AL

    #This loop will go through each of the 8 bits in byte. Shifting helps check top bit
    mov    $8, %edx          # Bit counter = 8

bit_loop:
    shl    %al               # Shift AL left (bit into carry)

    #checking carry flag (set when the top bit was 1). If it wasn’t 1, skip next part.
    pushf                    # Save flags to check carry
    pop    %edi              # Move flags into edi
    test   $1, %edi          # Check Carry Flag
    jz     skip_xor

    #If the top bit was 1, XOR the current result with the CRC-8 polynomial
    mov    $0x07, %bl        # CRC-8 polynomial
    xor    %al, %bl
    mov    %bl, %al

skip_xor:
    dec    %edx
    cmp    $0, %edx
    jne    bit_loop

    inc    %esi              # Next byte
    dec    %ecx
    cmp    $0, %ecx
    jne    next_byte         #Keep going if more bytes left


done_crc:
    and    $0xFF, %eax       # Ensure EAX contains just 8 bits

    # Function epilogue
    pop    %edx
    pop    %ecx
    pop    %ebx
    pop    %edi
    pop    %esi
    mov    %ebp, %esp
    pop    %ebp
    ret
