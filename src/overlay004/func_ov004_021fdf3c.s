; func_ov004_021fdf3c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220b4b0
        .extern data_ov004_02293c70
        .extern func_020908c0
        .extern func_02097364
        .extern func_02097528
        .extern func_02097668
        .extern func_02097dc4
        .extern func_ov004_021ff92c
        .global func_ov004_021fdf3c
        .arm
func_ov004_021fdf3c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    bl func_02097dc4
    ldr r0, _LIT1
    ldr r0, [r0]
    add r0, r0, #0x88
    bl func_02097364
    ldr r0, _LIT1
    ldr r0, [r0]
    add r0, r0, #0x88
    bl func_02097528
    ldr r0, _LIT1
    ldr r0, [r0]
    add r0, r0, #0x88
    bl func_02097668
    ldr r0, _LIT1
    ldr r0, [r0]
    ldrh r0, [r0, #0xe4]
    bl func_020908c0
    ldr r0, _LIT1
    mov r2, #0x0
    ldr r1, [r0]
    strh r2, [r1, #0xe4]
    ldr r0, [r0]
    bl func_ov004_021ff92c
    ldr r0, _LIT1
    mov r2, #0x0
    ldr r1, [r0]
    str r2, [r1]
    bl func_ov004_021ff92c
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_0220b4b0
_LIT1: .word data_ov004_02293c70
