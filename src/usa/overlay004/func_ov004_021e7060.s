; func_ov004_021e7060 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022938c0
        .global func_ov004_021e7060
        .arm
func_ov004_021e7060:
    ldr r1, _LIT0
    ldr r1, [r1]
    strb r0, [r1, #0x68]
    bx lr
_LIT0: .word data_ov004_022938c0
