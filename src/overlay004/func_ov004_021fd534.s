; func_ov004_021fd534 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c6c
        .global func_ov004_021fd534
        .arm
func_ov004_021fd534:
    ldr r2, _LIT0
    ldr r3, [r2]
    ldrb r3, [r3, #0xa90]
    strb r3, [r0]
    ldr r0, [r2]
    ldrb r2, [r0, #0xa90]
    ldrb r0, [r0, #0xa91]
    cmp r2, r0
    movne r0, #0x1
    strneb r0, [r1]
    moveq r0, #0x0
    streqb r0, [r1]
    ldr r0, _LIT0
    ldr r1, [r0]
    ldrb r0, [r1, #0xa90]
    strb r0, [r1, #0xa91]
    bx lr
_LIT0: .word data_ov004_02293c6c
