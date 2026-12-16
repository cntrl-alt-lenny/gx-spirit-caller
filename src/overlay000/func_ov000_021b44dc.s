; func_ov000_021b44dc - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern Copy32
        .extern Fill32
        .extern Task_InvokeLocked
        .extern Task_PostLocked
        .global func_ov000_021b44dc
        .arm
func_ov000_021b44dc:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0x8c
    mov r6, r0
    ldr r3, [r6]
    ldr r0, _LIT0
    sub r2, r2, r3
    umull r0, r4, r2, r0
    mov r5, r1
    ldmib r5, {r0, r1}
    mov r4, r4, lsr #0x3
    cmp r0, r1
    blt .L_80
    mov r8, r1, lsl #0x1
    mov r9, r8, lsl #0x2
    ldr r7, [r5]
    mov r0, r9
    mov r1, #0x4
    mov r2, #0x0
    bl Task_PostLocked
    str r0, [r5]
    mov r1, r0
    mov r2, r9
    mov r0, #0x0
    bl Fill32
    ldr r2, [r5, #0x8]
    ldr r1, [r5]
    mov r0, r7
    mov r2, r2, lsl #0x2
    bl Copy32
    mov r0, r7
    bl Task_InvokeLocked
    str r8, [r5, #0x8]
.L_80:
    ldr r2, [r5]
    ldr r0, [r5, #0x4]
    mov r1, #0x0
    str r4, [r2, r0, lsl #0x2]
    add r0, r1, #0x1
    ldr r2, [r5, #0x4]
    str r0, [sp]
    add r0, r2, #0x1
    str r0, [r5, #0x4]
    strb r1, [sp, #0x8]
    ldr r1, [r5]
    ldr r2, [r6]
    str r1, [sp, #0xc]
    ldr r0, [r5, #0x4]
    add r0, r1, r0, lsl #0x2
    sub r0, r0, #0x4
    str r0, [sp, #0x10]
.L_c4:
    ldr r0, [sp]
    add r3, sp, #0xc
    sub r0, r0, #0x1
    add r1, r3, r0, lsl #0x3
    ldr r3, [r3, r0, lsl #0x3]
    ldr r4, [r1, #0x4]
    str r0, [sp]
    cmp r3, r4
    bcs .L_260
    sub r0, r4, r3
    mov r0, r0, lsr #0x2
    cmp r0, #0xa
    bge .L_1a4
    add r0, r0, #0x1
    mov r6, #0xc
    mov ip, #0x4
    str r0, [sp, #0x4]
    mov r8, #0x0
    mov r9, #0x1
    mov r7, r6
.L_114:
    ldr r0, [sp, #0x4]
    mov fp, ip
    cmp ip, r0
    bge .L_188
    add r1, r3, ip, lsl #0x2
.L_128:
    subs r5, fp, ip
    bmi .L_178
.L_130:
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
    bne .L_178
    str r4, [r3, r5, lsl #0x2]
    str lr, [r1, r5, lsl #0x2]
    subs r5, r5, ip
    bpl .L_130
.L_178:
    ldr r0, [sp, #0x4]
    add fp, fp, #0x1
    cmp fp, r0
    blt .L_128
.L_188:
    ldr r0, _LIT1
    mov r4, ip
    smull r1, ip, r0, r4
    add ip, ip, r4, lsr #0x1f
    cmp ip, #0x0
    bgt .L_114
    b .L_260
.L_1a4:
    mov r9, #0xc
    mov r1, r0, asr #0x1
    sub r6, r3, #0x4
    add r5, r4, #0x4
    mov sl, #0x0
    mov fp, #0x1
    mov lr, r9
.L_1c0:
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
    bne .L_1c0
.L_200:
    ldr r0, [r5, #-0x4]!
    mla ip, r0, r9, r2
    ldr ip, [ip, #0x8]
    mov ip, ip, lsl #0xc
    cmp r8, ip, asr #0xc
    movgt ip, fp
    movle ip, sl
    cmp ip, #0x0
    bne .L_200
    cmp r6, r5
    strcc r0, [r6]
    strcc r7, [r5]
    bcc .L_1c0
    ldr r0, [sp]
    add r1, sp, #0xc
    add r1, r1, r0, lsl #0x3
    sub r6, r6, #0x4
    stmia r1, {r3, r6}
    add r0, r5, #0x4
    str r0, [r1, #0x8]
    ldr r0, [sp]
    str r4, [r1, #0xc]
    add r0, r0, #0x2
    str r0, [sp]
.L_260:
    ldr r0, [sp]
    cmp r0, #0x0
    bne .L_c4
    add sp, sp, #0x8c
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word 0xaaaaaaab
_LIT1: .word 0x55555556
