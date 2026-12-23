; func_ov004_021e7258 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b20
        .global func_ov004_021e7258
        .arm
func_ov004_021e7258:
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r0, #0x0
    movne r0, #0x1
    moveq r0, #0x0
    bx lr
_LIT0: .word data_ov004_02293b20
