; func_ov004_021f9ae0 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939e0
        .global func_ov004_021f9ae0
        .arm
func_ov004_021f9ae0:
    ldr r1, _LIT0
    ldr r1, [r1]
    add r1, r1, #0x1000
    str r0, [r1, #0x370]
    bx lr
_LIT0: .word data_ov004_022939e0
