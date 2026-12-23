; func_ov004_021e80e4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938f4
        .global func_ov004_021e80e4
        .arm
func_ov004_021e80e4:
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r0, #0x0
    moveq r0, #0x1
    movne r0, #0x0
    bx lr
_LIT0: .word data_ov004_022938f4
