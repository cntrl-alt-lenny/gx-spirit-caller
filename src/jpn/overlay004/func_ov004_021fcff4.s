; func_ov004_021fcff4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a0c
        .extern func_ov004_021fab50
        .extern func_ov004_021fabac
        .extern func_ov004_021faf14
        .extern func_ov004_021faf30
        .extern func_ov004_021fb038
        .extern func_ov004_021fb4d8
        .extern func_ov004_021fb698
        .extern func_ov004_021fc04c
        .global func_ov004_021fcff4
        .arm
func_ov004_021fcff4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fabac
    cmp r0, #0x7
    addls pc, pc, r0, lsl #0x2
    b .L_1dc
    b .L_184
    b .L_38
    b .L_5c
    b .L_f4
    b .L_1dc
    b .L_150
    b .L_1dc
    b .L_168
.L_38:
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldr r2, [r1]
    add r1, r2, #0x600
    ldrh r1, [r1, #0x4a]
    add r0, r2, r0
    bl func_ov004_021fb4d8
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_5c:
    mov r0, #0x2
    bl func_ov004_021fab50
    cmp r0, #0x0
    ldrne r0, _LIT0
    movne r1, #0x5
    ldrne r0, [r0]
    addne sp, sp, #0x4
    strneb r1, [r0, #0xa90]
    ldmneia sp!, {pc}
    mov r0, #0x3
    bl func_ov004_021fab50
    cmp r0, #0x0
    bne .L_a0
    mov r0, #0x4
    bl func_ov004_021fab50
    cmp r0, #0x0
    beq .L_b8
.L_a0:
    ldr r0, _LIT0
    mov r1, #0x6
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0xa90]
    ldmia sp!, {pc}
.L_b8:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0xa90]
    cmp r0, #0x5
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x2
    bl func_ov004_021fab50
    cmp r0, #0x0
    ldreq r0, _LIT0
    moveq r1, #0xd
    ldreq r0, [r0]
    add sp, sp, #0x4
    streqb r1, [r0, #0xa90]
    ldmia sp!, {pc}
.L_f4:
    bl func_ov004_021fb038
    cmp r0, #0x0
    beq .L_10c
    bl func_ov004_021faf30
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_10c:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0xa90]
    add r0, r0, #0xfa
    and r0, r0, #0xff
    cmp r0, #0x1
    addhi sp, sp, #0x4
    ldmhiia sp!, {pc}
    mov r0, #0x3
    bl func_ov004_021fab50
    cmp r0, #0x0
    ldreq r0, _LIT0
    moveq r1, #0x12
    ldreq r0, [r0]
    add sp, sp, #0x4
    streqb r1, [r0, #0xa90]
    ldmia sp!, {pc}
.L_150:
    ldr r0, _LIT0
    mov r1, #0x7
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0xa90]
    ldmia sp!, {pc}
.L_168:
    bl func_ov004_021faf14
    ldr r0, _LIT0
    mov r1, #0x1
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0xa90]
    ldmia sp!, {pc}
.L_184:
    bl func_ov004_021fc04c
    cmp r0, #0x0
    beq .L_1b4
    cmp r0, #0x1
    beq .L_1a8
    cmp r0, #0x3
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    b .L_1cc
.L_1a8:
    bl func_ov004_021fb698
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_1b4:
    ldr r0, _LIT0
    mov r1, #0x1f
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0xa90]
    ldmia sp!, {pc}
.L_1cc:
    ldr r0, _LIT0
    mov r1, #0x1f
    ldr r0, [r0]
    strb r1, [r0, #0xa90]
.L_1dc:
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293a0c
_LIT1: .word 0x00000ab4
