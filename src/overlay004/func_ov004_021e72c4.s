; func_ov004_021e72c4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b20
        .extern func_ov004_021e624c
        .extern func_ov004_021fe484
        .extern func_ov004_02200acc
        .global func_ov004_021e72c4
        .arm
func_ov004_021e72c4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x58]
    bl func_ov004_021fe484
    ldr r0, _LIT0
    ldr r1, _LIT1
    ldr r0, [r0]
    ldr r0, [r0, #0x5c]
    bl func_ov004_02200acc
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b20
_LIT1: .word func_ov004_021e624c
