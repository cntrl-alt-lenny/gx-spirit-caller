; func_ov004_021f8ad8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c30
        .global func_ov004_021f8ad8
        .arm
func_ov004_021f8ad8:
    ldr r1, _LIT0
    ldr r1, [r1]
    strb r0, [r1, #0x4f6]
    bx lr
_LIT0: .word data_ov004_02293c30
