; func_ov004_021fae20 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c48
        .global func_ov004_021fae20
        .arm
func_ov004_021fae20:
    ldr r1, _LIT0
    ldr r1, [r1]
    strh r0, [r1]
    bx lr
_LIT0: .word data_ov004_02293c48
