; func_ov004_021ebdd8 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293940
        .extern func_ov004_021e7744
        .extern func_ov004_021ec01c
        .extern func_ov004_021ec060
        .extern func_ov004_021ec090
        .extern func_ov004_021ec094
        .extern func_ov004_021f8924
        .global func_ov004_021ebdd8
        .arm
func_ov004_021ebdd8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ec094
    bl func_ov004_021ec090
    bl func_ov004_021ec060
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldrh r2, [r1]
    add r2, r2, #0x1
    strh r2, [r1]
    ldrh r1, [r1]
    cmp r1, r0
    addcc sp, sp, #0x4
    ldmccia sp!, {pc}
    bl func_ov004_021f8924
    ldr r0, _LIT2
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293940
_LIT1: .word 0x00000438
_LIT2: .word func_ov004_021ec01c
