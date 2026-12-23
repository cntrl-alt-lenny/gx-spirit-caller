; func_ov004_021ffac8 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a34
        .global func_ov004_021ffac8
        .arm
func_ov004_021ffac8:
    ldr r1, _LIT0
    ldr r1, [r1]
    ldrh r1, [r1, #0x36]
    and r1, r0, r1
    cmp r0, r1
    moveq r0, #0x1
    movne r0, #0x0
    bx lr
_LIT0: .word data_ov004_02293a34
