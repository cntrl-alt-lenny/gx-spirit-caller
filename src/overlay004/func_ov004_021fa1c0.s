; func_ov004_021fa1c0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c44
        .extern func_ov004_021fa130
        .extern func_ov004_02200acc
        .global func_ov004_021fa1c0
        .arm
func_ov004_021fa1c0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    ldr r3, [r1]
    ldrb r2, [r3, #0x1d]
    add r2, r2, #0x1
    strb r2, [r3, #0x1d]
    ldr r1, [r1]
    ldrb r1, [r1, #0x1d]
    cmp r1, #0x8
    addcc sp, sp, #0x4
    ldmccia sp!, {pc}
    ldr r1, _LIT1
    bl func_ov004_02200acc
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c44
_LIT1: .word func_ov004_021fa130
