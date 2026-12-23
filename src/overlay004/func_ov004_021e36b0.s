; func_ov004_021e36b0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293ac8
        .global func_ov004_021e36b0
        .arm
func_ov004_021e36b0:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrsb r0, [r0, #0x16]
    bx lr
_LIT0: .word data_ov004_02293ac8
