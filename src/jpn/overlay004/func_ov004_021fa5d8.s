; func_ov004_021fa5d8 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939e4
        .global func_ov004_021fa5d8
        .arm
func_ov004_021fa5d8:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrsb r0, [r0, #0x1b]
    bx lr
_LIT0: .word data_ov004_022939e4
