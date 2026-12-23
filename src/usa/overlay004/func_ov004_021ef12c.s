; func_ov004_021ef12c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0229395c
        .extern func_02094500
        .extern func_ov004_021e7060
        .extern func_ov004_021e7074
        .extern func_ov004_021e7088
        .extern func_ov004_021e709c
        .extern func_ov004_021e7744
        .extern func_ov004_021eea88
        .extern func_ov004_021eebec
        .extern func_ov004_021eed94
        .extern func_ov004_021eedf4
        .extern func_ov004_021ef068
        .extern func_ov004_021ef090
        .extern func_ov004_021f8988
        .global func_ov004_021ef12c
        .arm
func_ov004_021ef12c:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    bl func_ov004_021e709c
    mov r4, r0
    cmp r4, #0x0
    bgt .L_28
    cmp r4, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, pc}
    b .L_204
.L_28:
    sub r0, r4, #0x10
    cmp r0, #0x3
    addls pc, pc, r0, lsl #0x2
    b .L_204
    b .L_50
    b .L_100
    b .L_158
    b .L_180
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_50:
    ldr r0, _LIT0
    ldr r1, [r0]
    ldrb r0, [r1, #0x14]
    cmp r0, #0x0
    bne .L_70
    ldrb r0, [r1, #0xa]
    cmp r0, #0x0
    beq .L_328
.L_70:
    mov r0, #0x3
    bl func_ov004_021f8988
    ldr r1, _LIT0
    mov r0, #0x3
    ldr r2, [r1]
    ldrb r1, [r2, #0x14]
    mul r0, r1, r0
    add r0, r0, #0x2
    add r0, r2, r0
    ldrb r0, [r0, #0x8]
    cmp r0, #0x0
    subeq r0, r1, #0x1
    streqb r0, [r2, #0x14]
    ldr r0, _LIT0
    mov r2, #0x3
    ldr r0, [r0]
    mov r1, #0x0
    ldrb r3, [r0, #0x14]
    add r0, r0, #0x8
    mla r0, r3, r2, r0
    bl func_02094500
    ldr r0, _LIT0
    ldr r1, [r0]
    ldrb r0, [r1, #0x14]
    cmp r0, #0x0
    bne .L_ec
    ldrb r0, [r1, #0xa]
    cmp r0, #0x0
    bne .L_ec
    mov r0, #0x0
    bl func_ov004_021e7088
.L_ec:
    mov r0, #0x1
    bl func_ov004_021e7074
    mov r0, #0x0
    bl func_ov004_021e7060
    b .L_328
.L_100:
    ldr r0, _LIT0
    ldr r2, [r0]
    ldrb r1, [r2, #0x14]
    cmp r1, #0x3
    bcs .L_328
    mov r0, #0x3
    mul r0, r1, r0
    add r0, r0, #0x2
    add r0, r2, r0
    ldrb r0, [r0, #0x8]
    cmp r0, #0x0
    beq .L_328
    mov r0, #0x1
    bl func_ov004_021f8988
    ldr r1, _LIT0
    mov r0, #0x0
    ldr r2, [r1]
    ldrb r1, [r2, #0x14]
    add r1, r1, #0x1
    strb r1, [r2, #0x14]
    bl func_ov004_021e7060
    b .L_328
.L_158:
    ldr r0, _LIT0
    mov r2, #0x0
    ldr r1, [r0]
    mov r0, #0x7
    strb r2, [r1, #0x15]
    bl func_ov004_021f8988
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_180:
    bl func_ov004_021eea88
    cmp r0, #0x0
    beq .L_1a8
    mov r0, #0x6
    bl func_ov004_021f8988
    ldr r0, _LIT0
    mov r1, #0x1
    ldr r0, [r0]
    strb r1, [r0, #0x15]
    b .L_1c0
.L_1a8:
    ldr r0, _LIT0
    mov r2, #0x2
    ldr r1, [r0]
    mov r0, #0x9
    strb r2, [r1, #0x15]
    bl func_ov004_021f8988
.L_1c0:
    ldr r1, _LIT0
    mov r3, #0x3
    ldr r2, [r1]
    ldr r0, _LIT2
    strb r3, [r2, #0x14]
    ldr r1, [r1]
    ldr r2, [r1, #0x4]
    ldr r1, [r2]
    and r0, r1, r0
    orr r0, r0, #0x200
    str r0, [r2]
    bl func_ov004_021eed94
    bl func_ov004_021eebec
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_204:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x14]
    cmp r0, #0x3
    bne .L_228
    mov r0, #0x1a
    bl func_ov004_021ef090
    cmp r0, #0x0
    bne .L_328
.L_228:
    mov r0, #0x1
    bl func_ov004_021f8988
    ldr r1, _LIT0
    mov r0, #0x3
    ldr r3, [r1]
    ldrb r2, [r3, #0x14]
    add r5, r3, #0x8
    mul lr, r2, r0
    add r0, lr, #0x2
    ldrb r3, [r5, r0]
    add ip, r5, r0
    cmp r3, #0x0
    streqb r4, [ip]
    beq .L_2cc
    add r2, lr, #0x1
    ldrb r0, [r5, r2]
    add r2, r5, r2
    cmp r0, #0x0
    bne .L_2a8
    strb r3, [r2]
    mov r0, #0x1a
    strb r4, [ip]
    bl func_ov004_021ef090
    cmp r0, #0x0
    beq .L_2cc
    ldr r0, _LIT0
    ldr r1, [r0]
    ldrb r0, [r1, #0x14]
    cmp r0, #0x3
    addcc r0, r0, #0x1
    strccb r0, [r1, #0x14]
    b .L_2cc
.L_2a8:
    strb r0, [r5, lr]
    ldrb r0, [ip]
    strb r0, [r2]
    strb r4, [ip]
    ldr r1, [r1]
    ldrb r0, [r1, #0x14]
    cmp r0, #0x3
    addcc r0, r0, #0x1
    strccb r0, [r1, #0x14]
.L_2cc:
    mov r0, #0x1
    bl func_ov004_021e7088
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x14]
    cmp r0, #0x3
    bcs .L_2f4
    mov r0, #0x1
    bl func_ov004_021e7060
    b .L_2fc
.L_2f4:
    mov r0, #0x0
    bl func_ov004_021e7060
.L_2fc:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x14]
    cmp r0, #0x3
    bne .L_328
    mov r0, #0x1a
    bl func_ov004_021ef090
    cmp r0, #0x0
    beq .L_328
    mov r0, #0x0
    bl func_ov004_021e7074
.L_328:
    bl func_ov004_021eedf4
    bl func_ov004_021eed94
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_0229395c
_LIT1: .word func_ov004_021ef068
_LIT2: .word 0xc1fffcff
