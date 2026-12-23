; func_ov004_021feb4c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a24
        .global func_ov004_021feb4c
        .arm
func_ov004_021feb4c:
    ldr r2, _LIT0
    ldr r1, _LIT1
    ldr r2, [r2]
    add r1, r2, r1
    cmp r0, r1
    moveq r0, #0x1
    streqb r0, [r2, #0x794]
    movne r0, #0x1
    strneb r0, [r2, #0x795]
    bx lr
_LIT0: .word data_ov004_02293a24
_LIT1: .word 0x00000718
