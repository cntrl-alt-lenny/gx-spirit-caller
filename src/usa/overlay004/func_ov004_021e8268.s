; func_ov004_021e8268 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022938f8
        .global func_ov004_021e8268
        .arm
func_ov004_021e8268:
    ldr r3, _LIT0
    ldmia r0, {r0, r1, r2}
    ldr r3, [r3]
    stmia r3, {r0, r1, r2}
    bx lr
_LIT0: .word data_ov004_022938f8
