; func_ov004_021e7908 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b40
        .global func_ov004_021e7908
        .arm
func_ov004_021e7908:
    ldr r2, _LIT0
    str r0, [r2, #0x8]
    str r1, [r2, #0xc]
    bx lr
_LIT0: .word data_ov004_02293b40
