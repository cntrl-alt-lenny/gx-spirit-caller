; func_ov004_021f919c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c3c
        .global func_ov004_021f919c
        .arm
func_ov004_021f919c:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x14]
    cmp r0, #0x0
    movne r0, #0x1
    moveq r0, #0x0
    bx lr
_LIT0: .word data_ov004_02293c3c
