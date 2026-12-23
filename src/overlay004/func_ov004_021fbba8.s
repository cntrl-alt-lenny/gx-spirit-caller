; func_ov004_021fbba8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c68
        .global func_ov004_021fbba8
        .arm
func_ov004_021fbba8:
    ldr r1, _LIT0
    ldr r1, [r1]
    str r0, [r1, #0x4c]
    bx lr
_LIT0: .word data_ov004_02293c68
