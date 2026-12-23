; func_ov004_021e2100 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220a350
        .extern func_020a7368
        .extern func_020a7440
        .extern func_020aaddc
        .global func_ov004_021e2100
        .thumb
func_ov004_021e2100:
    push {r4, r5, r6, r7, lr}
    sub sp, #0x74
    str r0, [sp]
    str r1, [sp, #0x4]
    str r2, [sp, #0x8]
    mov r0, #0x0
    str r0, [sp, #0xc]
    str r0, [sp, #0x10]
    ldr r0, [sp]
    add r5, r0, #0x4
    lsl r0, r1, #0x0
    add r4, r0, #0x4
    ldr r0, [sp, #0xc]
    str r0, [sp, #0x20]
    ldr r0, [sp]
    ldr r0, [r0]
    cmp r0, #0x0
    bls .L_ce
    ldr r0, [sp, #0xc]
    str r0, [sp, #0x28]
    str r0, [sp, #0x24]
.L_2a:
    add r2, sp, #0x30
    mov r1, #0x22
.L_2e:
    ldr r0, [sp, #0x24]
    strb r0, [r2]
    add r2, r2, #0x1
    sub r1, r1, #0x1
    cmp r1, #0x0
    bne .L_2e
    add r0, sp, #0x30
    add r1, r5, #0x4
    mov r2, #0x20
    bl func_020a7368
    ldr r2, [r5]
    ldr r1, [sp, #0x28]
    add r0, sp, #0x30
    strb r1, [r0, r2]
    lsl r7, r1, #0x0
    ldr r0, [sp, #0x4]
    ldr r0, [r0]
    str r0, [sp, #0x1c]
    cmp r0, #0x0
    bls .L_b2
    ldr r6, [r5]
.L_5a:
    cmp r6, #0x0
    beq .L_b2
    cmp r6, #0x20
    bhi .L_b2
    cmp r6, #0x1
    bne .L_70
    ldrb r0, [r5, #0x4]
    cmp r0, #0x0
    beq .L_b2
    cmp r0, #0x20
    beq .L_b2
.L_70:
    add r0, sp, #0x30
    bl func_020aaddc
    add r2, r0, #0x0
    add r0, sp, #0x30
    add r1, r4, #0x4
    bl func_020a7440
    cmp r0, #0x0
    bne .L_a8
    add r0, r5, #0x0
    add r0, #0x28
    add r1, r4, #0x0
    add r1, #0x28
    mov r2, #0x4
    bl func_020a7440
    cmp r0, #0x0
    bne .L_a8
    ldrh r1, [r5, #0x2e]
    ldrh r0, [r4, #0x2e]
    cmp r1, r0
    beq .L_a8
    cmp r1, #0x0
    bne .L_a8
    mov r0, #0x1
    str r0, [sp, #0xc]
    b .L_b2
.L_a8:
    add r4, #0x30
    add r7, r7, #0x1
    ldr r0, [sp, #0x1c]
    cmp r7, r0
    bcc .L_5a
.L_b2:
    ldr r0, [sp, #0xc]
    cmp r0, #0x0
    bne .L_ce
    add r5, #0x30
    ldr r0, [sp, #0x4]
    add r4, r0, #0x4
    ldr r0, [sp, #0x20]
    add r0, r0, #0x1
    str r0, [sp, #0x20]
    ldr r0, [sp]
    ldr r1, [r0]
    ldr r0, [sp, #0x20]
    cmp r0, r1
    bcc .L_2a
.L_ce:
    ldr r0, [sp, #0xc]
    cmp r0, #0x0
    bne .L_1b6
    add r2, sp, #0x50
    add r2, #0x2
    mov r1, #0x22
    mov r0, #0x0
.L_dc:
    strb r0, [r2]
    add r2, r2, #0x1
    sub r1, r1, #0x1
    cmp r1, #0x0
    bne .L_dc
    mov r0, #0x0
    str r0, [sp, #0x14]
    str r0, [sp, #0x18]
    ldr r0, [sp]
    add r5, r0, #0x4
    ldr r0, [sp, #0x4]
    add r4, r0, #0x4
    ldr r6, [sp, #0x14]
    ldr r0, [r0]
    cmp r0, #0x0
    bls .L_13c
    add r7, sp, #0x50
    add r7, #0x2
.L_100:
    add r0, r7, #0x0
    add r1, r4, #0x4
    mov r2, #0x20
    bl func_020a7368
    ldr r1, [r4]
    ldr r0, [sp, #0x14]
    strb r0, [r7, r1]
    ldr r0, _LIT0
    bl func_020aaddc
    add r2, r0, #0x0
    add r0, r7, #0x0
    ldr r1, _LIT0
    bl func_020a7440
    cmp r0, #0x0
    bne .L_130
    ldrh r0, [r4, #0x2e]
    cmp r0, #0x0
    bne .L_130
    mov r0, #0x1
    str r0, [sp, #0x18]
    b .L_13c
.L_130:
    add r4, #0x30
    add r6, r6, #0x1
    ldr r0, [sp, #0x4]
    ldr r0, [r0]
    cmp r6, r0
    bcc .L_100
.L_13c:
    mov r0, #0x0
    str r0, [sp, #0x20]
    ldr r0, [sp]
    ldr r0, [r0]
    cmp r0, #0x0
    bls .L_1a6
    ldr r7, _LIT0
    add r4, sp, #0x50
    add r4, #0x2
    ldr r0, [sp, #0x20]
    str r0, [sp, #0x2c]
.L_152:
    add r0, r4, #0x0
    add r1, r5, #0x4
    mov r2, #0x20
    bl func_020a7368
    ldr r1, [r5]
    ldr r0, [sp, #0x2c]
    strb r0, [r4, r1]
    add r0, r4, #0x0
    bl func_020aaddc
    add r6, r0, #0x0
    add r0, r7, #0x0
    bl func_020aaddc
    cmp r6, r0
    bne .L_194
    add r0, r7, #0x0
    bl func_020aaddc
    add r2, r0, #0x0
    add r0, r4, #0x0
    add r1, r7, #0x0
    bl func_020a7440
    cmp r0, #0x0
    bne .L_194
    ldrh r0, [r5, #0x2e]
    cmp r0, #0x0
    bne .L_194
    mov r0, #0x1
    str r0, [sp, #0x14]
    b .L_1a6
.L_194:
    add r5, #0x30
    ldr r0, [sp, #0x20]
    add r0, r0, #0x1
    str r0, [sp, #0x20]
    ldr r0, [sp]
    ldr r1, [r0]
    ldr r0, [sp, #0x20]
    cmp r0, r1
    bcc .L_152
.L_1a6:
    ldr r0, [sp, #0x14]
    cmp r0, #0x0
    beq .L_1b6
    ldr r0, [sp, #0x18]
    cmp r0, #0x0
    bne .L_1b6
    mov r0, #0x1
    str r0, [sp, #0xc]
.L_1b6:
    ldr r0, [sp, #0xc]
    cmp r0, #0x0
    beq .L_1c6
    ldr r1, [sp, #0x20]
    ldr r0, [sp, #0x8]
    str r1, [r0]
    mov r0, #0x1
    str r0, [sp, #0x10]
.L_1c6:
    ldr r0, [sp, #0x10]
    add sp, #0x74
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
_LIT0: .word data_ov004_0220a350
