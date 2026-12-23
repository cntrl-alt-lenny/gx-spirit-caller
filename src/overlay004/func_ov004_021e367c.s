; func_ov004_021e367c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293ac8
        .global func_ov004_021e367c
        .arm
func_ov004_021e367c:
    ldr r1, _LIT0
    ldr r1, [r1]
    strb r0, [r1, #0x16]
    bx lr
_LIT0: .word data_ov004_02293ac8
