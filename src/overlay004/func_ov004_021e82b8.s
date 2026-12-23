; func_ov004_021e82b8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b54
        .global func_ov004_021e82b8
        .arm
func_ov004_021e82b8:
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldr r1, [r1]
    add r0, r1, r0
    bx lr
_LIT0: .word data_ov004_02293b54
_LIT1: .word 0x0001e280
