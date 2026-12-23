; func_ov004_021dfc34 - byte-exact Thumb disassembly of USA overlay 4.

        .text
        .global func_ov004_021dfc34
        .thumb
func_ov004_021dfc34:
    mov r1, #0x0
    str r1, [r0, #0x14]
    ldr r1, [r0, #0x14]
    str r1, [r0, #0x10]
    ldr r1, _LIT0
    str r1, [r0]
    ldr r1, _LIT1
    str r1, [r0, #0x4]
    ldr r1, _LIT2
    str r1, [r0, #0x8]
    ldr r1, _LIT3
    str r1, [r0, #0xc]
    bx lr
    .short 0x46c0
_LIT0: .word 0x67452301
_LIT1: .word 0xefcdab89
_LIT2: .word 0x98badcfe
_LIT3: .word 0x10325476
