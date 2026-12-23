; func_ov004_021f01b0 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293964
        .extern data_ov004_0229396c
        .extern data_ov004_02293970
        .extern data_ov004_02293974
        .extern func_ov004_021f0530
        .extern func_ov004_021f05fc
        .extern func_ov004_021f0778
        .extern func_ov004_021f0824
        .extern func_ov004_021f14c8
        .extern func_ov004_021f7680
        .extern func_ov004_021f88a0
        .extern func_ov004_021f8988
        .extern func_ov004_02200900
        .global func_ov004_021f01b0
        .arm
func_ov004_021f01b0:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r5, r0
    bl func_ov004_021f88a0
    ldr r1, _LIT0
    mov r4, #0x0
    ldrb r2, [r1]
    cmp r2, #0x8
    bne .L_48
    ldrb r0, [r0, #0xf5]
    cmp r0, #0x0
    bne .L_48
    cmp r5, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, pc}
    cmp r5, #0x2
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, pc}
.L_48:
    cmp r2, #0x0
    bgt .L_5c
    cmp r2, #0x0
    beq .L_7c
    b .L_204
.L_5c:
    sub r0, r2, #0xa
    cmp r0, #0x3
    addls pc, pc, r0, lsl #0x2
    b .L_204
    b .L_ac
    b .L_e8
    b .L_160
    b .L_160
.L_7c:
    cmp r5, #0x1
    ldreq r0, _LIT0
    moveq r1, #0xb
    streqb r1, [r0]
    beq .L_300
    cmp r5, #0x3
    ldreq r0, _LIT1
    movne r4, #0x2
    ldreqb r1, [r0]
    addeq r1, r1, #0x1
    streqb r1, [r0]
    b .L_300
.L_ac:
    cmp r5, #0x1
    ldreq r0, _LIT1
    ldreqb r1, [r0]
    subeq r1, r1, #0x1
    streqb r1, [r0]
    beq .L_300
    cmp r5, #0x3
    movne r4, #0x2
    bne .L_300
    ldr r1, _LIT2
    ldr r0, _LIT0
    ldr r1, [r1]
    ldrb r1, [r1, #0x42]
    strb r1, [r0]
    b .L_300
.L_e8:
    cmp r5, #0x1
    bne .L_128
    ldr r0, _LIT2
    ldr r0, [r0]
    ldrb r0, [r0, #0x47]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {r4, r5, pc}
    mov r0, #0x9
    bl func_ov004_021f8988
    ldr r0, _LIT2
    mov r1, #0x1
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0x47]
    ldmia sp!, {r4, r5, pc}
.L_128:
    cmp r5, #0x3
    movne r4, #0x2
    bne .L_300
    ldr r2, _LIT0
    mov r3, #0x0
    ldr r1, _LIT1
    ldr r0, _LIT3
    strb r3, [r2]
    strb r3, [r1]
    strh r3, [r0]
    bl func_ov004_021f14c8
    mov r0, #0x0
    bl func_ov004_021f7680
    b .L_300
.L_160:
    ldr r0, _LIT2
    cmp r5, #0x1
    ldr r1, [r0]
    strb r2, [r1, #0x42]
    bne .L_1a8
    ldr r2, _LIT0
    mov ip, #0xa
    ldr r1, _LIT1
    mov r5, #0x3
    ldr r0, _LIT3
    mov r3, #0x91
    strb ip, [r2]
    strb r5, [r1]
    strh r3, [r0]
    bl func_ov004_021f14c8
    mov r0, #0x37
    bl func_ov004_021f7680
    b .L_300
.L_1a8:
    cmp r5, #0x3
    bne .L_1e4
    ldr r0, [r0]
    ldrb r0, [r0, #0x47]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {r4, r5, pc}
    mov r0, #0x9
    bl func_ov004_021f8988
    ldr r0, _LIT2
    mov r1, #0x1
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0x47]
    ldmia sp!, {r4, r5, pc}
.L_1e4:
    cmp r2, #0xc
    ldreq r0, _LIT0
    moveq r1, #0xd
    streqb r1, [r0]
    ldrne r0, _LIT0
    movne r1, #0xc
    strneb r1, [r0]
    b .L_300
.L_204:
    cmp r5, #0x1
    bne .L_254
    ldr r0, _LIT1
    ldrb r1, [r0]
    cmp r1, #0x0
    subne r1, r1, #0x1
    strneb r1, [r0]
    bne .L_300
    mov r0, #0x13
    bl func_ov004_021f8988
    mov r0, #0x0
    ldr r1, _LIT4
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200900
    ldr r1, _LIT2
    add sp, sp, #0x4
    ldr r1, [r1]
    str r0, [r1, #0x38]
    ldmia sp!, {r4, r5, pc}
.L_254:
    cmp r5, #0x3
    bne .L_2a4
    ldr r0, _LIT1
    ldrb r1, [r0]
    cmp r1, #0x3
    addcc r1, r1, #0x1
    strccb r1, [r0]
    bcc .L_300
    mov r0, #0x13
    bl func_ov004_021f8988
    mov r0, #0x0
    ldr r1, _LIT5
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200900
    ldr r1, _LIT2
    add sp, sp, #0x4
    ldr r1, [r1]
    str r0, [r1, #0x38]
    ldmia sp!, {r4, r5, pc}
.L_2a4:
    cmp r2, #0x2
    ldreq r0, _LIT0
    moveq r1, #0x3
    mov r4, #0x2
    streqb r1, [r0]
    beq .L_2f4
    cmp r2, #0x3
    ldreq r0, _LIT0
    streqb r4, [r0]
    beq .L_2f4
    cmp r2, #0x7
    ldreq r0, _LIT0
    moveq r1, #0x8
    streqb r1, [r0]
    beq .L_2f4
    cmp r2, #0x8
    bne .L_300
    ldr r0, _LIT0
    mov r1, #0x7
    strb r1, [r0]
.L_2f4:
    mov r0, #0x8
    bl func_ov004_021f8988
    bl func_ov004_021f05fc
.L_300:
    cmp r4, #0x2
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, pc}
    mov r0, #0x8
    bl func_ov004_021f8988
    cmp r4, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {r4, r5, pc}
    bl func_ov004_021f0530
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293964
_LIT1: .word data_ov004_0229396c
_LIT2: .word data_ov004_02293974
_LIT3: .word data_ov004_02293970
_LIT4: .word func_ov004_021f0824
_LIT5: .word func_ov004_021f0778
