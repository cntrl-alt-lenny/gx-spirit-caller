; func_ov004_021e80cc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938f4
        .global func_ov004_021e80cc
        .arm
func_ov004_021e80cc:
    ldr r1, _LIT0
    ldr r1, [r1]
    add r1, r1, #0x1e000
    str r0, [r1, #0x298]
    bx lr
_LIT0: .word data_ov004_022938f4
