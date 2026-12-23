; func_ov004_021fdb14 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0220b24c
        .extern data_ov004_02293a10
        .extern func_02093b08
        .extern func_020946dc
        .extern func_02097e1c
        .extern func_02097efc
        .extern func_02097f44
        .extern func_02098294
        .extern func_ov004_021fda6c
        .extern func_ov004_021fe6b4
        .extern func_ov004_021ff6cc
        .extern func_ov004_021ff740
        .global func_ov004_021fdb14
        .arm
func_ov004_021fdb14:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0x4c
    ldr r3, _LIT0
    mov r6, r0
    ldr r0, [r3]
    mov r5, r1
    ldr r0, [r0, #0x84]
    mov r4, r2
    bl func_ov004_021fe6b4
    add r0, sp, #0x4
    bl func_02098294
    add r0, sp, #0x4
    mov r1, r6
    bl func_02097f44
    cmp r0, #0x0
    bne .L_44
    bl func_02093b08
.L_44:
    ldr r1, [sp, #0x2c]
    ldr r0, [sp, #0x28]
    mov r2, #0x2
    sub r7, r1, r0
    cmp r5, #0x0
    ldr r1, _LIT1
    mov r0, r6
    strne r7, [r5]
    bl func_ov004_021fda6c
    cmp r0, #0x0
    mvnne r6, #0x3
    moveq r6, r4
    mov r0, r7
    mov r1, r6
    bl func_ov004_021ff740
    mov r1, r0
    add r0, sp, #0x4
    mov r2, r7
    str r1, [sp]
    bl func_02097e1c
    add r0, sp, #0x4
    bl func_02097efc
    cmp r6, #0x0
    ldrgt r0, [sp]
    addgt sp, sp, #0x4c
    ldmgtia sp!, {r4, r5, r6, r7, pc}
    ldr r0, [sp]
    cmp r5, #0x0
    ldr r0, [r0]
    mov r1, r4
    mov r0, r0, lsr #0x8
    strne r0, [r5]
    bl func_ov004_021ff740
    mov r4, r0
    ldr r0, [sp]
    mov r1, r4
    bl func_020946dc
    add r0, sp, #0x0
    bl func_ov004_021ff6cc
    mov r0, r4
    add sp, sp, #0x4c
    ldmia sp!, {r4, r5, r6, r7, pc}
_LIT0: .word data_ov004_02293a10
_LIT1: .word data_ov004_0220b24c
