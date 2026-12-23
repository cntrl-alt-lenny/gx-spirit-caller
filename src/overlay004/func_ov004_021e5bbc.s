; func_ov004_021e5bbc - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b1c
        .extern func_ov004_021e4424
        .extern func_ov004_021fe484
        .extern func_ov004_02200acc
        .global func_ov004_021e5bbc
        .arm
func_ov004_021e5bbc:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x114]
    bl func_ov004_021fe484
    ldr r0, _LIT0
    ldr r1, _LIT1
    ldr r0, [r0]
    ldr r0, [r0, #0x118]
    bl func_ov004_02200acc
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b1c
_LIT1: .word func_ov004_021e4424
