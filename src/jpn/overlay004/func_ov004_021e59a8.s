; func_ov004_021e59a8 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938bc
        .extern func_ov004_021e4210
        .extern func_ov004_021fe224
        .extern func_ov004_0220086c
        .global func_ov004_021e59a8
        .arm
func_ov004_021e59a8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x114]
    bl func_ov004_021fe224
    ldr r0, _LIT0
    ldr r1, _LIT1
    ldr r0, [r0]
    ldr r0, [r0, #0x118]
    bl func_ov004_0220086c
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022938bc
_LIT1: .word func_ov004_021e4210
