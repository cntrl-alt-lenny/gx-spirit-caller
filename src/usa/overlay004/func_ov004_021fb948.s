; func_ov004_021fb948 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a08
        .global func_ov004_021fb948
        .arm
func_ov004_021fb948:
    ldr r1, _LIT0
    ldr r1, [r1]
    str r0, [r1, #0x4c]
    bx lr
_LIT0: .word data_ov004_02293a08
