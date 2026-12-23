; func_ov004_021f7a34 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02209888
        .extern data_ov004_0220988c
        .extern data_ov004_02293c2c
        .extern func_020928cc
        .extern func_02094688
        .extern func_0209e19c
        .extern func_020a7440
        .global func_ov004_021f7a34
        .arm
func_ov004_021f7a34:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0xac
    ldr r1, _LIT0
    str r0, [sp]
    ldr r2, [r1]
    mov r1, #0x400
    add r0, r2, #0xf00
    add r2, r2, #0x1300
    str r2, [sp, #0x4]
    bl func_020928cc
    ldr r0, [sp]
    ldrh r1, [r0, #0xe]
    mov r0, #0x0
    str r0, [sp, #0x8]
    cmp r1, #0x0
    addle sp, sp, #0xac
    ldmleia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
    str r0, [sp, #0xc]
    str r0, [sp, #0x10]
    str r0, [sp, #0x20]
    str r0, [sp, #0x18]
    mov r0, #0x20
    str r0, [sp, #0x14]
    mov r0, #0x2
    str r0, [sp, #0x24]
    mov r0, #0x1
    ldr fp, _LIT1
    add r5, sp, #0x28
    mov r6, #0x6
    mov r4, #0x4
    str r0, [sp, #0x1c]
.L_7c:
    ldr r1, [sp]
    ldr r0, [sp, #0x8]
    add r0, r1, r0, lsl #0x2
    ldr sl, [r0, #0x10]
    ldrb r0, [sl, #0xc]
    cmp r0, #0x0
    beq .L_1ec
    ldrh r0, [sl, #0x3c]
    cmp r0, #0x0
    bne .L_1ec
    ldr r9, [sp, #0xc]
    ldr r8, [sp, #0x4]
    add r7, sl, #0x4
.L_b0:
    mov r0, r7
    add r1, r8, #0x20
    mov r2, r6
    bl func_020a7440
    cmp r0, #0x0
    beq .L_d8
    add r8, r8, #0x2a
    add r9, r9, #0x1
    cmp r9, #0x14
    blt .L_b0
.L_d8:
    cmp r9, #0x14
    bne .L_11c
    ldr r9, [sp, #0x10]
    ldr r7, [sp, #0x4]
.L_e8:
    add r0, r7, #0x20
    mov r1, fp
    mov r2, r6
    bl func_020a7440
    cmp r0, #0x0
    beq .L_110
    add r7, r7, #0x2a
    add r9, r9, #0x1
    cmp r9, #0x14
    blt .L_e8
.L_110:
    cmp r9, #0x14
    addeq sp, sp, #0xac
    ldmeqia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
.L_11c:
    ldr r0, [sp, #0x4]
    mov r1, #0x2a
    mla r7, r9, r1, r0
    add r0, sl, #0x4
    add r1, r7, #0x20
    mov r2, r6
    bl func_02094688
    ldr r2, [sp, #0x14]
    add r0, sl, #0xc
    mov r1, r7
    bl func_02094688
    ldr r1, [sp]
    ldr r0, [sp, #0x8]
    add r0, r1, r0, lsl #0x1
    ldrh r0, [r0, #0x50]
    strh r0, [r7, #0x26]
    ldrh r0, [sl, #0x2c]
    ands r0, r0, #0x10
    ldreq r0, [sp, #0x18]
    streqb r0, [r7, #0x28]
    beq .L_1ec
    ldr r0, [sp, #0x1c]
    mov r1, sl
    strb r0, [r7, #0x28]
    mov r0, r5
    bl func_0209e19c
    ldrb r8, [sp, #0x28]
    ldr r9, [sp, #0x20]
    cmp r8, #0x0
    ble .L_1ec
.L_194:
    add r1, r5, r9, lsl #0x3
    ldrb r0, [r1, #0x4]
    cmp r0, #0x30
    ldreq r0, [sp, #0x24]
    streqb r0, [r7, #0x28]
    beq .L_1ec
    cmp r0, #0xdd
    bne .L_1e0
    ldrb r0, [r1, #0x5]
    cmp r0, #0x4
    bcc .L_1e0
    ldr r0, [r1, #0x8]
    ldr r1, _LIT2
    mov r2, r4
    bl func_020a7440
    cmp r0, #0x0
    ldreq r0, [sp, #0x24]
    streqb r0, [r7, #0x28]
    beq .L_1ec
.L_1e0:
    add r9, r9, #0x1
    cmp r9, r8
    blt .L_194
.L_1ec:
    ldr r0, [sp, #0x8]
    add r0, r0, #0x1
    str r0, [sp, #0x8]
    ldr r0, [sp]
    ldrh r1, [r0, #0xe]
    ldr r0, [sp, #0x8]
    cmp r0, r1
    blt .L_7c
    add sp, sp, #0xac
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov004_02293c2c
_LIT1: .word data_ov004_0220988c
_LIT2: .word data_ov004_02209888
