; func_ov004_021ee3c8 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022092ec
        .extern data_ov004_02293958
        .extern func_ov004_021e5950
        .extern func_ov004_021e76cc
        .extern func_ov004_021e7744
        .extern func_ov004_021ede4c
        .extern func_ov004_021ee0d0
        .extern func_ov004_021ee2c4
        .extern func_ov004_021fa638
        .global func_ov004_021ee3c8
        .arm
func_ov004_021ee3c8:
    stmdb sp!, {lr}
    sub sp, sp, #0x14
    ldr r0, _LIT0
    ldr r1, [r0]
    ldr r0, [r0, #0x4]
    str r1, [sp, #0x4]
    str r0, [sp, #0x8]
    bl func_ov004_021e5950
    cmp r0, #0x0
    addne sp, sp, #0x14
    ldmneia sp!, {pc}
    ldr r0, _LIT1
    ldr r0, [r0]
    ldrb r0, [r0, #0x2a]
    cmp r0, #0x0
    bne .L_50
    ldr r0, _LIT2
    bl func_ov004_021e7744
    add sp, sp, #0x14
    ldmia sp!, {pc}
.L_50:
    cmp r0, #0x2
    bne .L_84
    mov ip, #0x0
    mov r0, #0x6
    mov r1, #0x3
    mov r2, #0x1
    mvn r3, #0x0
    str ip, [sp]
    bl func_ov004_021fa638
    ldr r0, _LIT3
    bl func_ov004_021e7744
    add sp, sp, #0x14
    ldmia sp!, {pc}
.L_84:
    add r1, sp, #0xc
    mov r0, #0x0
    bl func_ov004_021e76cc
    mov r0, #0x0
    str r0, [sp]
    ldr r2, [sp, #0xc]
    add r0, sp, #0x4
    ldr r0, [r0, r2, lsl #0x2]
    mov r1, #0x2
    mov r2, #0x1
    mvn r3, #0x0
    bl func_ov004_021fa638
    ldr r0, _LIT4
    bl func_ov004_021e7744
    add sp, sp, #0x14
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022092ec
_LIT1: .word data_ov004_02293958
_LIT2: .word func_ov004_021ee2c4
_LIT3: .word func_ov004_021ede4c
_LIT4: .word func_ov004_021ee0d0
