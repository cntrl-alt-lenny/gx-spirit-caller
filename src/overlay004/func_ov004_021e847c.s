; func_ov004_021e847c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b58
        .global func_ov004_021e847c
        .arm
func_ov004_021e847c:
    ldr r3, _LIT0
    ldmia r0, {r0, r1, r2}
    ldr r3, [r3]
    stmia r3, {r0, r1, r2}
    bx lr
_LIT0: .word data_ov004_02293b58
