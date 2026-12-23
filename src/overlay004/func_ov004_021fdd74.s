; func_ov004_021fdd74 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220b4ac
        .extern data_ov004_02293c70
        .extern func_02093bfc
        .extern func_020947d0
        .extern func_02097f10
        .extern func_02097ff0
        .extern func_02098038
        .extern func_02098388
        .extern func_ov004_021fdccc
        .extern func_ov004_021fe914
        .extern func_ov004_021ff92c
        .extern func_ov004_021ff9a0
        .global func_ov004_021fdd74
        .arm
func_ov004_021fdd74:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0x4c
    ldr r3, _LIT0
    mov r6, r0
    ldr r0, [r3]
    mov r5, r1
    ldr r0, [r0, #0x84]
    mov r4, r2
    bl func_ov004_021fe914
    add r0, sp, #0x4
    bl func_02098388
    add r0, sp, #0x4
    mov r1, r6
    bl func_02098038
    cmp r0, #0x0
    bne .L_44
    bl func_02093bfc
.L_44:
    ldr r1, [sp, #0x2c]
    ldr r0, [sp, #0x28]
    mov r2, #0x2
    sub r7, r1, r0
    cmp r5, #0x0
    ldr r1, _LIT1
    mov r0, r6
    strne r7, [r5]
    bl func_ov004_021fdccc
    cmp r0, #0x0
    mvnne r6, #0x3
    moveq r6, r4
    mov r0, r7
    mov r1, r6
    bl func_ov004_021ff9a0
    mov r1, r0
    add r0, sp, #0x4
    mov r2, r7
    str r1, [sp]
    bl func_02097f10
    add r0, sp, #0x4
    bl func_02097ff0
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
    bl func_ov004_021ff9a0
    mov r4, r0
    ldr r0, [sp]
    mov r1, r4
    bl func_020947d0
    add r0, sp, #0x0
    bl func_ov004_021ff92c
    mov r0, r4
    add sp, sp, #0x4c
    ldmia sp!, {r4, r5, r6, r7, pc}
_LIT0: .word data_ov004_02293c70
_LIT1: .word data_ov004_0220b4ac
