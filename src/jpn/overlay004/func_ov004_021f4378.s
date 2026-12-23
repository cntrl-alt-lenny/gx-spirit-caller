; func_ov004_021f4378 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293990
        .extern data_ov004_02293994
        .extern func_ov004_021f4598
        .extern func_ov004_021f8988
        .global func_ov004_021f4378
        .arm
func_ov004_021f4378:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r3, _LIT0
    mov r1, #0x1
    ldrb r2, [r3]
    cmp r2, #0x6
    addls pc, pc, r2, lsl #0x2
    b .L_1f8
    b .L_3c
    b .L_80
    b .L_c4
    b .L_108
    b .L_134
    b .L_178
    b .L_1b8
.L_3c:
    ldr r2, _LIT1
    cmp r0, #0x0
    ldr r2, [r2]
    mov ip, #0x0
    strb ip, [r2, #0x1c]
    moveq r0, #0x2
    streqb r0, [r3]
    beq .L_1f8
    cmp r0, #0x2
    streqb r1, [r3]
    beq .L_1f8
    cmp r0, #0x1
    moveq r0, #0x3
    streqb r0, [r3]
    movne r0, #0x4
    strneb r0, [r3]
    b .L_1f8
.L_80:
    ldr r2, _LIT1
    cmp r0, #0x0
    ldr r2, [r2]
    moveq r0, #0x0
    strb r1, [r2, #0x1c]
    streqb r0, [r3]
    beq .L_1f8
    cmp r0, #0x2
    moveq r0, #0x2
    streqb r0, [r3]
    beq .L_1f8
    cmp r0, #0x1
    moveq r0, #0x3
    streqb r0, [r3]
    movne r0, #0x5
    strneb r0, [r3]
    b .L_1f8
.L_c4:
    ldr r2, _LIT1
    mov ip, #0x2
    ldr r2, [r2]
    cmp r0, #0x0
    strb ip, [r2, #0x1c]
    streqb r1, [r3]
    beq .L_1f8
    cmp r0, #0x2
    moveq r0, #0x0
    streqb r0, [r3]
    beq .L_1f8
    cmp r0, #0x1
    moveq r0, #0x3
    streqb r0, [r3]
    movne r0, #0x6
    strneb r0, [r3]
    b .L_1f8
.L_108:
    ldr r2, _LIT1
    cmp r0, #0x1
    ldr r2, [r2]
    ldrb ip, [r2, #0x1c]
    add r2, ip, #0x4
    streqb r2, [r3]
    beq .L_1f8
    cmp r0, #0x3
    streqb ip, [r3]
    movne r1, #0x0
    b .L_1f8
.L_134:
    ldr r2, _LIT1
    cmp r0, #0x0
    ldr r2, [r2]
    mov ip, #0x0
    strb ip, [r2, #0x1c]
    moveq r0, #0x6
    streqb r0, [r3]
    beq .L_1f8
    cmp r0, #0x2
    moveq r0, #0x5
    streqb r0, [r3]
    beq .L_1f8
    cmp r0, #0x1
    streqb ip, [r3]
    movne r0, #0x3
    strneb r0, [r3]
    b .L_1f8
.L_178:
    ldr r2, _LIT1
    cmp r0, #0x0
    ldr r2, [r2]
    moveq r0, #0x4
    strb r1, [r2, #0x1c]
    streqb r0, [r3]
    beq .L_1f8
    cmp r0, #0x2
    moveq r0, #0x6
    streqb r0, [r3]
    beq .L_1f8
    cmp r0, #0x1
    streqb r1, [r3]
    movne r0, #0x3
    strneb r0, [r3]
    b .L_1f8
.L_1b8:
    ldr r2, _LIT1
    cmp r0, #0x0
    ldr r2, [r2]
    mov ip, #0x2
    strb ip, [r2, #0x1c]
    moveq r0, #0x5
    streqb r0, [r3]
    beq .L_1f8
    cmp r0, #0x2
    moveq r0, #0x4
    streqb r0, [r3]
    beq .L_1f8
    cmp r0, #0x1
    streqb ip, [r3]
    movne r0, #0x3
    strneb r0, [r3]
.L_1f8:
    cmp r1, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    mov r0, #0x8
    bl func_ov004_021f8988
    bl func_ov004_021f4598
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293990
_LIT1: .word data_ov004_02293994
