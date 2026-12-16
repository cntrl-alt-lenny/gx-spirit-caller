; func_ov000_021af7d0 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_020bef80
        .extern data_ov000_021c7594
        .extern data_ov000_021c7840
        .extern data_ov000_021c7a40
        .extern func_0201d620
        .extern func_ov000_021aaee4
        .extern func_ov000_021ab01c
        .global func_ov000_021af7d0
        .arm
func_ov000_021af7d0:
    stmdb sp!, {r3, r4, r5, r6, r7, r8, r9, sl, lr}
    sub sp, sp, #0x24
    str r0, [sp, #0x8]
    mov sl, r1
    mov r4, r2
    mov r5, r3
    cmp r0, #0x0
    beq .L_3c
    ldr r0, _LIT0
    ldr r0, [r0, #0x2c]
    mov r0, r0, lsl #0x8
    movs r0, r0, lsr #0x1f
    bne .L_64
    add sp, sp, #0x24
    ldmia sp!, {r3, r4, r5, r6, r7, r8, r9, sl, pc}
.L_3c:
    ldr r0, _LIT0
    ldr r0, [r0, #0x8]
    cmp r0, #0x0
    addeq sp, sp, #0x24
    ldmeqia sp!, {r3, r4, r5, r6, r7, r8, r9, sl, pc}
    ldr r0, _LIT0
    ldr r0, [r0, #0x4]
    cmp r0, #0x0
    addne sp, sp, #0x24
    ldmneia sp!, {r3, r4, r5, r6, r7, r8, r9, sl, pc}
.L_64:
    ldr r0, [sp, #0x8]
    cmp r0, #0x0
    ldrne r8, _LIT1
    ldreq r0, _LIT0
    ldreq r8, [r0, #0x8]
    ldr r0, [sp, #0x8]
    cmp r0, #0x0
    ldrne r9, _LIT2
    bne .L_9c
    ldr r0, _LIT0
    ldr r1, _LIT3
    ldr r0, [r0, #0x4]
    bl func_0201d620
    add r9, r0, #0xc
.L_9c:
    ldr r1, [sp, #0x48]
    ldr r3, _LIT4
    mov r1, r1, asr #0xc
    sub r0, r5, r4
    rsb r5, r1, r1, lsl #0x10
    smull r2, r6, r3, r5
    mov r1, r5, lsr #0x1f
    add r6, r5, r6
    add r6, r1, r6, asr #0x7
    mov r3, r6, asr #0x4
    movs r1, r0, asr #0x1
    add r0, r4, r1
    ldr r2, _LIT5
    mov r3, r3, lsl #0x2
    ldrsh r2, [r2, r3]
    rsbmi r1, r1, #0x0
    ldr r4, _LIT4
    smull r3, r2, r1, r2
    adds r3, r3, #0x800
    adc r1, r2, #0x0
    mov r2, r3, lsr #0xc
    orr r2, r2, r1, lsl #0x14
    ldr r5, _LIT6
    add r7, r0, r2
    mov r6, #0x0
.L_100:
    ldrh r0, [r8]
    add r3, sp, #0x14
    and r1, r0, #0x1f
    str r1, [sp, #0x20]
    mov r1, r0, asr #0x5
    mov r0, r0, asr #0xa
    and r1, r1, #0x1f
    and r0, r0, #0x1f
    str r0, [sp, #0x18]
    str r1, [sp, #0x1c]
    add r0, sp, #0x10
    str r0, [sp]
    add r0, sp, #0xc
    str r0, [sp, #0x4]
    ldr r1, [sp, #0x20]
    ldr r0, [sp, #0x1c]
    rsb r1, fp, r1, lsl #0x14
    rsb r2, fp, r0, lsl #0x14
    smull ip, r0, r5, r1
    add r0, r1, r0
    mov r1, r1, lsr #0x1f
    add r0, r1, r0, asr #0x4
    smull ip, r1, r5, r2
    add r1, r2, r1
    mov r2, r2, lsr #0x1f
    add r1, r2, r1, asr #0x4
    ldr r2, [sp, #0x18]
    rsb ip, fp, r2, lsl #0x14
    smull lr, r2, r5, ip
    add r2, ip, r2
    mov ip, ip, lsr #0x1f
    add r2, ip, r2, asr #0x4
    bl func_ov000_021aaee4
    cmp sl, #0x0
    beq .L_1a0
    cmp sl, #0x1
    beq .L_1bc
    cmp sl, #0x2
    beq .L_1d8
    b .L_200
.L_1a0:
    ldr r0, [sp, #0x14]
    add r0, r0, r7
    str r0, [sp, #0x14]
    cmp r0, #0x168000
    subgt r0, r0, #0x168000
    strgt r0, [sp, #0x14]
    b .L_200
.L_1bc:
    ldr r0, [sp, #0x10]
    add r0, r0, r7
    str r0, [sp, #0x10]
    cmp r0, #0x1000
    subgt r0, r0, #0x1000
    strgt r0, [sp, #0x10]
    b .L_200
.L_1d8:
    ldr r0, [sp, #0xc]
    add r0, r0, r7
    str r0, [sp, #0xc]
    cmp r0, #0x1000
    movgt r0, #0x1000
    strgt r0, [sp, #0xc]
    bgt .L_200
    cmp r0, #0x0
    movlt r0, #0x0
    strlt r0, [sp, #0xc]
.L_200:
    ldr r1, [sp, #0x10]
    add r0, sp, #0x20
    str r1, [sp]
    ldr r2, [sp, #0xc]
    add r1, sp, #0x1c
    str r2, [sp, #0x4]
    ldr r3, [sp, #0x14]
    add r2, sp, #0x18
    bl func_ov000_021ab01c
    ldr r1, [sp, #0x20]
    ldr r0, [sp, #0x18]
    rsb r2, r1, r1, lsl #0x5
    rsb r1, r0, r0, lsl #0x5
    smull r0, r3, r4, r2
    add r3, r2, r3
    mov r0, r2, lsr #0x1f
    add r3, r0, r3, asr #0x7
    mov r0, r3, asr #0xc
    and r3, r0, #0x1f
    smull r0, r2, r4, r1
    add r2, r1, r2
    mov r0, r1, lsr #0x1f
    ldr r1, [sp, #0x1c]
    add r2, r0, r2, asr #0x7
    mov r0, r2, asr #0xc
    rsb r1, r1, r1, lsl #0x5
    smull ip, r2, r4, r1
    add r2, r1, r2
    mov r1, r1, lsr #0x1f
    add r2, r1, r2, asr #0x7
    mov r0, r0, lsl #0x1b
    mov r1, r2, asr #0xc
    mov r0, r0, lsr #0x11
    mov r1, r1, lsl #0x1b
    add r6, r6, #0x1
    mov r0, r0, lsl #0x10
    mov r1, r1, lsr #0x16
    orr r0, r1, r0, lsr #0x10
    orr r0, r3, r0
    add r8, r8, #0x2
    strh r0, [r9], #0x2
    cmp r6, #0x100
    blt .L_100
    ldr r0, [sp, #0x8]
    cmp r0, #0x0
    beq .L_2d4
    ldr r0, _LIT0
    add sp, sp, #0x24
    ldr r0, [r0, #0x2c]
    orr r1, r0, #0x400000
    ldr r0, _LIT0
    str r1, [r0, #0x2c]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, r9, sl, pc}
.L_2d4:
    ldr r0, _LIT0
    ldr r0, [r0, #0x2c]
    orr r1, r0, #0x200000
    ldr r0, _LIT0
    str r1, [r0, #0x2c]
    add sp, sp, #0x24
    ldmia sp!, {r3, r4, r5, r6, r7, r8, r9, sl, pc}
_LIT0: .word data_ov000_021c7594
_LIT1: .word data_ov000_021c7840
_LIT2: .word data_ov000_021c7a40
_LIT3: .word 0x50414c54
_LIT4: .word 0x80808081
_LIT5: .word data_020bef80
_LIT6: .word 0x84210843
