; func_ov004_021eeff4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02209584
        .extern data_ov004_02293bbc
        .global func_ov004_021eeff4
        .arm
func_ov004_021eeff4:
    ldr r0, _LIT0
    ldr r2, [r0]
    mov r0, #0x3
    ldrb r3, [r2, #0x14]
    ldr ip, [r2, #0x4]
    cmp r3, #0x3
    movgt r3, #0x3
    mul r1, r3, r0
    ldr r0, _LIT1
    add r1, r1, #0x2
    ldrb r3, [r0, r1]
    ldr r0, _LIT2
    ldr r2, [ip]
    ldr r1, _LIT3
    and r3, r3, r0
    and r0, r2, r1
    orr r0, r0, #0x28
    orr r0, r0, r3, lsl #0x10
    str r0, [ip]
    bx lr
_LIT0: .word data_ov004_02293bbc
_LIT1: .word data_ov004_02209584
_LIT2: .word 0x000001ff
_LIT3: .word 0xfe00ff00
