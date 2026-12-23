; func_ov004_021fabc0 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022939e8
        .global func_ov004_021fabc0
        .arm
func_ov004_021fabc0:
    ldr r1, _LIT0
    ldr r1, [r1]
    strh r0, [r1]
    bx lr
_LIT0: .word data_ov004_022939e8
