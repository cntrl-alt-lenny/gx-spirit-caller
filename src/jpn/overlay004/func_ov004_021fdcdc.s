; func_ov004_021fdcdc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0220b250
        .extern data_ov004_02293a10
        .extern func_020907d8
        .extern func_02097270
        .extern func_02097434
        .extern func_02097574
        .extern func_02097cd0
        .extern func_ov004_021ff6cc
        .global func_ov004_021fdcdc
        .arm
func_ov004_021fdcdc:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    bl func_02097cd0
    ldr r0, _LIT1
    ldr r0, [r0]
    add r0, r0, #0x88
    bl func_02097270
    ldr r0, _LIT1
    ldr r0, [r0]
    add r0, r0, #0x88
    bl func_02097434
    ldr r0, _LIT1
    ldr r0, [r0]
    add r0, r0, #0x88
    bl func_02097574
    ldr r0, _LIT1
    ldr r0, [r0]
    ldrh r0, [r0, #0xe4]
    bl func_020907d8
    ldr r0, _LIT1
    mov r2, #0x0
    ldr r1, [r0]
    strh r2, [r1, #0xe4]
    ldr r0, [r0]
    bl func_ov004_021ff6cc
    ldr r0, _LIT1
    mov r2, #0x0
    ldr r1, [r0]
    str r2, [r1]
    bl func_ov004_021ff6cc
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_0220b250
_LIT1: .word data_ov004_02293a10
