; func_ov004_021e70b0 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938c0
        .extern func_ov004_021e6038
        .extern func_ov004_021fe224
        .extern func_ov004_0220086c
        .global func_ov004_021e70b0
        .arm
func_ov004_021e70b0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x58]
    bl func_ov004_021fe224
    ldr r0, _LIT0
    ldr r1, _LIT1
    ldr r0, [r0]
    ldr r0, [r0, #0x5c]
    bl func_ov004_0220086c
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022938c0
_LIT1: .word func_ov004_021e6038
