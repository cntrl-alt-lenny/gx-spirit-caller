; func_ov004_021f8878 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939d0
        .global func_ov004_021f8878
        .arm
func_ov004_021f8878:
    ldr r1, _LIT0
    ldr r1, [r1]
    strb r0, [r1, #0x4f6]
    bx lr
_LIT0: .word data_ov004_022939d0
