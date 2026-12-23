; func_ov004_021f8aec - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c30
        .global func_ov004_021f8aec
        .arm
func_ov004_021f8aec:
    ldr r1, _LIT0
    ldr r1, [r1]
    strb r0, [r1, #0x4f5]
    bx lr
_LIT0: .word data_ov004_02293c30
