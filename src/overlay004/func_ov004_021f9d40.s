; func_ov004_021f9d40 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c40
        .global func_ov004_021f9d40
        .arm
func_ov004_021f9d40:
    ldr r1, _LIT0
    ldr r1, [r1]
    add r1, r1, #0x1000
    str r0, [r1, #0x370]
    bx lr
_LIT0: .word data_ov004_02293c40
