; func_ov004_021e82e0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b54
        .global func_ov004_021e82e0
        .arm
func_ov004_021e82e0:
    ldr r1, _LIT0
    ldr r1, [r1]
    add r1, r1, #0x1e000
    str r0, [r1, #0x298]
    bx lr
_LIT0: .word data_ov004_02293b54
