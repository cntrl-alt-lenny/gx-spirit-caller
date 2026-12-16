; func_ov000_021b4e38 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern Fill32
        .extern Task_InvokeLocked
        .extern func_020931f8
        .extern func_ov000_021b44b4
        .extern func_ov000_021b44dc
        .extern func_ov000_021b4758
        .extern func_ov000_021b49d8
        .extern func_ov000_021b4ac4
        .extern func_ov000_021b4cdc
        .extern func_ov000_021b4db4
        .extern func_ov000_021b4e1c
        .extern func_ov000_021b5358
        .extern func_ov000_021b53a0
        .extern func_ov011_021d2278
        .extern func_ov011_021d2290
        .extern func_ov011_021d2330
        .extern func_ov011_021d2390
        .extern func_ov011_021d2428
        .extern func_ov011_021d2c5c
        .global func_ov000_021b4e38
        .arm
func_ov000_021b4e38:
    stmdb sp!, {r3, r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0x48
    mov r9, r1
    mov sl, r0
    add r1, r9, #0x2c
    mov r0, r9
    ldmia r1, {r1, r2}
    bl func_ov011_021d2278
    movs r6, r0
    addeq sp, sp, #0x48
    moveq r0, #0x1
    ldmeqia sp!, {r3, r4, r5, r6, r7, r8, r9, sl, fp, pc}
    ldr r1, [r6, #0x2c]
    mov r1, r1, lsl #0x1f
    movs r1, r1, lsr #0x1f
    bne .L_178
    bl func_ov000_021b4cdc
    ldr r0, [r9, #0x3c]
    mov r7, #0x0
    mov r0, r0, lsl #0x10
    movs r0, r0, lsr #0x10
    beq .L_a4
    mov r8, r7
    mov fp, r7
    mov r4, r7
.L_64:
    ldr r0, [r9, #0x38]
    ldr r1, [r0, r8]
    add r5, r0, r8
    cmp r1, #0x0
    beq .L_8c
    ldr r2, [r5, #0x8]
    mov r0, fp
    mov r2, r2, lsl #0x1
    bl Fill32
    str r4, [r5, #0x4]
.L_8c:
    ldr r0, [r9, #0x3c]
    add r7, r7, #0x1
    mov r0, r0, lsl #0x10
    cmp r7, r0, lsr #0x10
    add r8, r8, #0xc
    bcc .L_64
.L_a4:
    add r0, sp, #0x2c
    ldmia r9, {r1, r2}
    bl func_ov011_021d2290
    ldrh r2, [sp, #0x2c]
    ldrh r1, [sp, #0x2e]
    sub r3, sp, #0x4
    mov r0, r9
    strh r2, [r3]
    strh r1, [r3, #0x2]
    ldr r2, [r3]
    add r1, r9, #0x8
    bl func_ov000_021b4ac4
    mov r4, r0
    ldr r0, [r4, #0x4]
    ldr r1, _LIT0
    orr r0, r0, #0x100000
    bic r0, r0, #0x200000
    str r0, [r4, #0x4]
    ldr r2, [r4, #0x8]
    add r0, sp, #0x28
    and r2, r2, r1
    orr r2, r2, r1, lsl #0x14
    str r2, [r4, #0x8]
    ldr r3, [r4, #0x4]
    add r2, r6, #0x24
    and r1, r3, r1, lsl #0x14
    str r1, [r4, #0x4]
    ldmia r2, {r1, r2}
    bl func_ov011_021d2290
    ldrh r1, [r4]
    ldrh r0, [r4, #0x2]
    sub r3, sp, #0x4
    strh r1, [r3]
    strh r0, [r3, #0x2]
    ldrh r2, [sp, #0x28]
    ldrh r1, [sp, #0x2a]
    ldr r0, [r3]
    strh r2, [r3]
    strh r1, [r3, #0x2]
    ldr r1, [r3]
    bl func_ov011_021d2330
    mov r1, #0x100000
    ldr r2, [r4, #0x8]
    rsb r1, r1, #0x0
    and r3, r2, r1
    ldr r2, _LIT0
    add r1, r6, #0xc
    and r0, r0, r2
    orr r0, r3, r0
    str r0, [r4, #0x8]
    mov r2, r4
    mov r0, sl
    bl func_ov000_021b44dc
.L_178:
    bl func_020931f8
    add r0, r6, #0xc
    bl func_ov000_021b49d8
    cmp r0, #0x0
    bne .L_510
.L_18c:
    mov r0, sl
    add r1, r6, #0xc
    bl func_ov000_021b44b4
    mov fp, r0
    mov r0, #0xc
    mul r8, fp, r0
    ldr r1, [sl]
    add r2, r9, #0x2c
    mov r0, r6
    add r1, r1, r8
    ldmia r2, {r2, r3}
    bl func_ov000_021b4db4
    cmp r0, #0x0
    beq .L_1f4
    ldr r1, [sl]
    mov r0, sl
    add r1, r1, r8
    bl func_ov000_021b53a0
    ldr r1, [r9, #0x40]
    mov r0, sl
    orr r1, r1, #0x100
    str r1, [r9, #0x40]
    bl func_ov000_021b5358
    add sp, sp, #0x48
    mov r0, #0x1
    ldmia sp!, {r3, r4, r5, r6, r7, r8, r9, sl, fp, pc}
.L_1f4:
    mov r0, #0x0
    str r0, [sp, #0x3c]
    ldr r1, [sl]
    add r2, sp, #0x3c
    mov r0, r9
    add r1, r1, r8
    bl func_ov011_021d2428
    ldr r0, [sp, #0x40]
    cmp r0, #0x0
    beq .L_48c
    mov r1, fp, lsl #0x14
    str r1, [sp]
    add r1, sl, #0x24
    mvn r4, #0x0
    str r1, [sp, #0x4]
    add r1, r4, #0x100000
    sub r5, sp, #0x4
    str r1, [sp, #0x10]
    str r1, [sp, #0xc]
    str r1, [sp, #0x8]
    str r1, [sp, #0x1c]
    str r1, [sp, #0x18]
    str r1, [sp, #0x14]
.L_250:
    cmp r0, #0x0
    moveq r0, #0x0
    beq .L_274
    ldr r0, [sp, #0x40]
    ldr r1, [sp, #0x3c]
    sub r2, r0, #0x1
    mov r0, #0xc
    mla r0, r2, r0, r1
    str r2, [sp, #0x40]
.L_274:
    ldrh r1, [r0]
    ldrh r0, [r0, #0x2]
    strh r1, [sp, #0x24]
    strh r0, [sp, #0x26]
    ldrsh r1, [sp, #0x24]
    ldrsh r0, [sp, #0x26]
    strh r1, [sp, #0x30]
    strh r0, [sp, #0x32]
    ldr r0, [sl]
    add r0, r0, r8
    ldr r0, [r0, #0x8]
    mov r0, r0, asr #0x14
    cmp r0, r4
    beq .L_2f0
    ldrh r2, [sp, #0x30]
    ldrh r1, [sp, #0x32]
    mov r0, sl
    strh r2, [sp, #0x20]
    strh r1, [sp, #0x22]
    mov r1, fp
    bl func_ov000_021b4e1c
    ldrsh r2, [r0]
    ldrsh r1, [sp, #0x20]
    cmp r2, r1
    ldreqsh r1, [r0, #0x2]
    ldreqsh r0, [sp, #0x22]
    cmpeq r1, r0
    movne r0, #0x1
    moveq r0, #0x0
    cmp r0, #0x0
    beq .L_480
.L_2f0:
    ldr r2, [sp, #0x38]
    ldr r1, [sp, #0x10]
    add r0, sp, #0x30
    and r2, r2, r1
    ldr r1, [sp]
    orr r1, r2, r1
    str r1, [sp, #0x38]
    ldr r7, [sl]
    ldr r1, [sp, #0x4]
    add r7, r7, r8
    ldmia r1, {r2, r3}
    mov r1, r7
    bl func_ov011_021d2390
    ldr r1, [r7, #0x4]
    ldr r2, [sp, #0x34]
    mov r1, r1, lsl #0xc
    add r1, r0, r1, asr #0xc
    ldr r0, [sp, #0xc]
    and r2, r2, r4, lsl #0x14
    and r0, r1, r0
    orr r0, r2, r0
    ldr r2, [sp, #0x38]
    str r0, [sp, #0x34]
    mov r1, r0, lsl #0xc
    ldr r0, [sp, #0x8]
    and r2, r2, r4, lsl #0x14
    and r1, r0, r1, asr #0xc
    orr r1, r2, r1
    str r1, [sp, #0x38]
    ldrh r3, [sp, #0x30]
    ldrh r2, [sp, #0x32]
    mov r0, r9
    add r1, r9, #0x8
    strh r3, [r5]
    strh r2, [r5, #0x2]
    ldr r2, [r5]
    bl func_ov000_021b4ac4
    mov r2, r0
    ldr r0, [r2, #0x4]
    mov r0, r0, lsl #0xb
    movs r0, r0, lsr #0x1f
    beq .L_3b4
    ldr r1, [sp, #0x38]
    ldr r0, [r2, #0x8]
    mov r1, r1, lsl #0xc
    mov r1, r1, asr #0xc
    mov r0, r0, lsl #0xc
    cmp r1, r0, asr #0xc
    bgt .L_480
.L_3b4:
    ldr r0, [r2, #0x4]
    mov r0, r0, lsl #0xa
    movs r0, r0, lsr #0x1f
    beq .L_3e0
    ldr r1, [sp, #0x38]
    ldr r0, [r2, #0x8]
    mov r1, r1, lsl #0xc
    mov r1, r1, asr #0xc
    mov r0, r0, lsl #0xc
    cmp r1, r0, asr #0xc
    bgt .L_480
.L_3e0:
    ldr r0, [r2, #0x4]
    bic r0, r0, #0x200000
    str r0, [r2, #0x4]
    ldr r3, [r2, #0x8]
    ldr r0, [sp, #0x1c]
    ldr r1, [sp, #0x38]
    and r3, r3, r0
    mov r0, r1, asr #0x14
    orr r0, r3, r0, lsl #0x14
    str r0, [r2, #0x8]
    ldr r1, [r2, #0x4]
    ldr r0, [sp, #0x34]
    and r3, r1, r4, lsl #0x14
    mov r1, r0, lsl #0xc
    ldr r0, [sp, #0x18]
    and r0, r0, r1, asr #0xc
    orr r0, r3, r0
    str r0, [r2, #0x4]
    ldr r1, [r2, #0x8]
    ldr r0, [sp, #0x38]
    and r3, r1, r4, lsl #0x14
    mov r1, r0, lsl #0xc
    ldr r0, [sp, #0x14]
    and r0, r0, r1, asr #0xc
    orr r0, r3, r0
    str r0, [r2, #0x8]
    ldr r0, [r2, #0x4]
    mov r0, r0, lsl #0xb
    movs r0, r0, lsr #0x1f
    beq .L_468
    mov r0, sl
    add r1, r6, #0xc
    bl func_ov000_021b4758
    b .L_480
.L_468:
    ldr r1, [r2, #0x4]
    mov r0, sl
    orr r1, r1, #0x100000
    str r1, [r2, #0x4]
    add r1, r6, #0xc
    bl func_ov000_021b44dc
.L_480:
    ldr r0, [sp, #0x40]
    cmp r0, #0x0
    bne .L_250
.L_48c:
    ldr r0, [sl]
    add r1, r0, r8
    ldr r0, [r1, #0x4]
    orr r0, r0, #0x200000
    str r0, [r1, #0x4]
    ldr r0, [sp, #0x3c]
    cmp r0, #0x0
    beq .L_4b8
    bl Task_InvokeLocked
    mov r0, #0x0
    str r0, [sp, #0x3c]
.L_4b8:
    bl func_ov011_021d2c5c
    cmp r0, #0x0
    beq .L_4e8
    ldr r0, [sp, #0x3c]
    cmp r0, #0x0
    beq .L_4dc
    bl Task_InvokeLocked
    mov r0, #0x0
    str r0, [sp, #0x3c]
.L_4dc:
    add sp, sp, #0x48
    mov r0, #0x0
    ldmia sp!, {r3, r4, r5, r6, r7, r8, r9, sl, fp, pc}
.L_4e8:
    ldr r0, [sp, #0x3c]
    cmp r0, #0x0
    beq .L_500
    bl Task_InvokeLocked
    mov r0, #0x0
    str r0, [sp, #0x3c]
.L_500:
    add r0, r6, #0xc
    bl func_ov000_021b49d8
    cmp r0, #0x0
    beq .L_18c
.L_510:
    mov r0, #0x0
    add sp, sp, #0x48
    ldmia sp!, {r3, r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word 0x000fffff
