; func_ov000_021b53a0 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern Fill32
        .extern Task_InvokeLocked
        .extern Task_PostLocked
        .global func_ov000_021b53a0
        .arm
func_ov000_021b53a0:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x8
    mov r6, r1
    ldr r1, [r6, #0x8]
    mov r5, #0x0
    mov r2, r1, asr #0x14
    sub r1, r5, #0x1
    mov r7, r0
    mov r3, r6
    cmp r2, r1
    mov r4, #0x1
    beq .L_58
    ldr r8, [r7]
    mov r0, #0xc
    mvn r1, #0x0
.L_3c:
    ldr r2, [r3, #0x8]
    add r4, r4, #0x1
    mov r2, r2, asr #0x14
    mla r3, r2, r0, r8
    ldr r2, [r3, #0x8]
    cmp r1, r2, asr #0x14
    bne .L_3c
.L_58:
    ldr r0, [r7, #0x18]
    cmp r0, #0x0
    beq .L_70
    bl Task_InvokeLocked
    mov r0, #0x0
    str r0, [r7, #0x18]
.L_70:
    mov r0, r4, lsl #0x2
    mov r1, #0x4
    mov r2, #0x0
    bl Task_PostLocked
    str r0, [r7, #0x18]
    str r4, [r7, #0x20]
    mov r0, #0x0
    str r0, [r7, #0x1c]
    ldr r1, [r7, #0x18]
    cmp r1, #0x0
    beq .L_b0
    ldr r2, [r7, #0x20]
    mov r2, r2, lsl #0x2
    bl Fill32
    mov r0, #0x0
    str r0, [r7, #0x1c]
.L_b0:
    str r4, [r7, #0x1c]
    ldrh r1, [r6]
    ldrh r0, [r6, #0x2]
    sub r2, r4, #0x1
    strh r1, [sp, #0x4]
    strh r0, [sp, #0x6]
    ldrsh r1, [sp, #0x4]
    ldr r8, [r7, #0x18]
    mov r3, r2, lsl #0x2
    strh r1, [r8, r3]
    ldrsh r0, [sp, #0x6]
    add r1, r8, r2, lsl #0x2
    add r5, r5, #0x1
    strh r0, [r1, #0x2]
    ldr r0, [r6, #0x8]
    mvn r1, #0x0
    mov r0, r0, asr #0x14
    cmp r0, r1
    addeq sp, sp, #0x8
    ldmeqia sp!, {r4, r5, r6, r7, r8, pc}
    mov r0, #0xc
.L_104:
    ldr r2, [r6, #0x8]
    add r5, r5, #0x1
    mov r2, r2, asr #0x14
    mul r3, r2, r0
    ldr r2, [r7]
    sub ip, r4, r5
    add r6, r2, r3
    ldrh r3, [r2, r3]
    ldrh r2, [r6, #0x2]
    ldr r8, [r7, #0x18]
    strh r3, [sp]
    strh r2, [sp, #0x2]
    ldrsh r3, [sp]
    mov lr, ip, lsl #0x2
    ldrsh r2, [sp, #0x2]
    strh r3, [r8, lr]
    add r3, r8, ip, lsl #0x2
    strh r2, [r3, #0x2]
    ldr r2, [r6, #0x8]
    cmp r1, r2, asr #0x14
    bne .L_104
    add sp, sp, #0x8
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
