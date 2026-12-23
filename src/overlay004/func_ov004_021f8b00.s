; func_ov004_021f8b00 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c30
        .global func_ov004_021f8b00
        .arm
func_ov004_021f8b00:
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x400
    bx lr
_LIT0: .word data_ov004_02293c30
