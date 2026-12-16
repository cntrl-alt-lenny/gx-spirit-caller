; func_ov000_021b4758 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .global func_ov000_021b4758
        .arm
func_ov000_021b4758:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0x94
    ldr r7, [r1, #0x4]
    mov r4, #0x0
    cmp r7, #0x0
    addle sp, sp, #0x94
    ldmleia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
    ldrh r3, [r2]
    ldrh r2, [r2, #0x2]
    ldr r5, [r1]
    strh r3, [sp, #0xa]
    strh r2, [sp, #0xc]
    ldrh r3, [sp, #0xa]
    ldrh r2, [sp, #0xc]
    ldr r6, [r0]
    mov lr, r4
    mov r9, #0x1
    mov r8, #0xc
.L_48:
    ldr sl, [r5]
    strh r3, [sp, #0xe]
    mul ip, sl, r8
    ldrsh fp, [r6, ip]
    ldrsh sl, [sp, #0xe]
    add ip, r6, ip
    strh r2, [sp, #0x10]
    cmp fp, sl
    ldreqsh fp, [ip, #0x2]
    ldreqsh sl, [sp, #0x10]
    cmpeq fp, sl
    moveq sl, r9
    movne sl, lr
    cmp sl, #0x0
    beq .L_264
    mov r5, #0x0
    strb r5, [sp, #0x8]
    ldr r3, [r1]
    ldr r2, [r0]
    add r0, r3, r4, lsl #0x2
    str r0, [sp, #0x14]
    ldr r1, [r1, #0x4]
    add r0, r5, #0x1
    str r0, [sp]
    add r0, r3, r1, lsl #0x2
    sub r0, r0, #0x4
    str r0, [sp, #0x18]
.L_b4:
    ldr r0, [sp]
    add r3, sp, #0x14
    sub r0, r0, #0x1
    add r1, r3, r0, lsl #0x3
    ldr r3, [r3, r0, lsl #0x3]
    ldr r4, [r1, #0x4]
    str r0, [sp]
    cmp r3, r4
    bcs .L_250
    sub r0, r4, r3
    mov r0, r0, lsr #0x2
    cmp r0, #0xa
    bge .L_194
    add r0, r0, #0x1
    mov r6, #0xc
    mov ip, #0x4
    str r0, [sp, #0x4]
    mov r8, #0x0
    mov r9, #0x1
    mov r7, r6
.L_104:
    ldr r0, [sp, #0x4]
    mov fp, ip
    cmp ip, r0
    bge .L_178
    add r1, r3, ip, lsl #0x2
.L_118:
    subs r5, fp, ip
    bmi .L_168
.L_120:
    ldr lr, [r3, r5, lsl #0x2]
    ldr r4, [r1, r5, lsl #0x2]
    mla r0, lr, r6, r2
    mla sl, r4, r7, r2
    ldr r0, [r0, #0x8]
    ldr sl, [sl, #0x8]
    mov r0, r0, lsl #0xc
    mov r0, r0, asr #0xc
    mov sl, sl, lsl #0xc
    cmp r0, sl, asr #0xc
    movgt r0, r9
    movle r0, r8
    cmp r0, #0x0
    bne .L_168
    str r4, [r3, r5, lsl #0x2]
    str lr, [r1, r5, lsl #0x2]
    subs r5, r5, ip
    bpl .L_120
.L_168:
    ldr r0, [sp, #0x4]
    add fp, fp, #0x1
    cmp fp, r0
    blt .L_118
.L_178:
    ldr r0, _LIT0
    mov r4, ip
    smull r1, ip, r0, r4
    add ip, ip, r4, lsr #0x1f
    cmp ip, #0x0
    bgt .L_104
    b .L_250
.L_194:
    mov r9, #0xc
    mov r1, r0, asr #0x1
    sub r6, r3, #0x4
    add r5, r4, #0x4
    mov sl, #0x0
    mov fp, #0x1
    mov lr, r9
.L_1b0:
    ldr r0, [r3, r1, lsl #0x2]
    mov r8, #0xc
    mla r8, r0, r8, r2
    ldr r0, [r8, #0x8]
    ldr r7, [r6, #0x4]!
    mov r0, r0, lsl #0xc
    mla r8, r7, lr, r2
    ldr ip, [r8, #0x8]
    mov r8, r0, asr #0xc
    mov ip, ip, lsl #0xc
    mov ip, ip, asr #0xc
    cmp ip, r0, asr #0xc
    movgt r0, #0x1
    movle r0, #0x0
    cmp r0, #0x0
    bne .L_1b0
.L_1f0:
    ldr r0, [r5, #-0x4]!
    mla ip, r0, r9, r2
    ldr ip, [ip, #0x8]
    mov ip, ip, lsl #0xc
    cmp r8, ip, asr #0xc
    movgt ip, fp
    movle ip, sl
    cmp ip, #0x0
    bne .L_1f0
    cmp r6, r5
    strcc r0, [r6]
    strcc r7, [r5]
    bcc .L_1b0
    ldr r0, [sp]
    add r1, sp, #0x14
    add r1, r1, r0, lsl #0x3
    sub r6, r6, #0x4
    stmia r1, {r3, r6}
    add r0, r5, #0x4
    str r0, [r1, #0x8]
    ldr r0, [sp]
    str r4, [r1, #0xc]
    add r0, r0, #0x2
    str r0, [sp]
.L_250:
    ldr r0, [sp]
    cmp r0, #0x0
    bne .L_b4
    add sp, sp, #0x94
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
.L_264:
    add r4, r4, #0x1
    cmp r4, r7
    add r5, r5, #0x4
    blt .L_48
    add sp, sp, #0x94
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word 0x55555556
