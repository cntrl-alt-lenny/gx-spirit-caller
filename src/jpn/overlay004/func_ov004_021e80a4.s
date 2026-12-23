; func_ov004_021e80a4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938f4
        .global func_ov004_021e80a4
        .arm
func_ov004_021e80a4:
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldr r1, [r1]
    add r0, r1, r0
    bx lr
_LIT0: .word data_ov004_022938f4
_LIT1: .word 0x0001e280
