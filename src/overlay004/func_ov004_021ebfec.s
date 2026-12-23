; func_ov004_021ebfec - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293ba0
        .extern func_ov004_021e7958
        .extern func_ov004_021ec230
        .extern func_ov004_021ec274
        .extern func_ov004_021ec2d0
        .extern func_ov004_021ec2d4
        .extern func_ov004_021f8b84
        .global func_ov004_021ebfec
        .arm
func_ov004_021ebfec:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ec2d4
    bl func_ov004_021ec2d0
    bl func_ov004_021ec274
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldrh r2, [r1]
    add r2, r2, #0x1
    strh r2, [r1]
    ldrh r1, [r1]
    cmp r1, r0
    addcc sp, sp, #0x4
    ldmccia sp!, {pc}
    bl func_ov004_021f8b84
    ldr r0, _LIT2
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293ba0
_LIT1: .word 0x00000438
_LIT2: .word func_ov004_021ec230
