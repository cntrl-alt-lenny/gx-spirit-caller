; func_ov004_021e7088 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938c0
        .global func_ov004_021e7088
        .arm
func_ov004_021e7088:
    ldr r1, _LIT0
    ldr r1, [r1]
    strb r0, [r1, #0x66]
    bx lr
_LIT0: .word data_ov004_022938c0
