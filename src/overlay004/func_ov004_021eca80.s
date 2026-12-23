; func_ov004_021eca80 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bac
        .extern data_ov004_02293bb0
        .extern data_ov004_02293bb4
        .extern func_ov004_021ec958
        .extern func_ov004_021ecbe4
        .extern func_ov004_021ecd50
        .extern func_ov004_021ed0f0
        .extern func_ov004_021f78e0
        .extern func_ov004_021f8be8
        .extern func_ov004_02200b60
        .global func_ov004_021eca80
        .arm
func_ov004_021eca80:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    mov r4, #0x1
    ldrb r2, [r1]
    cmp r2, #0x4
    addls pc, pc, r2, lsl #0x2
    b .L_10c
    b .L_30
    b .L_9c
    b .L_9c
    b .L_cc
    b .L_e4
.L_30:
    cmp r0, #0x1
    bne .L_7c
    ldr r0, _LIT1
    ldrh r0, [r0]
    cmp r0, #0x0
    moveq r0, #0x4
    streqb r0, [r1]
    beq .L_10c
    mov r0, #0x13
    bl func_ov004_021f8be8
    mov r0, #0x0
    ldr r1, _LIT2
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200b60
    ldr r1, _LIT3
    ldr r1, [r1]
    str r0, [r1, #0x38]
    ldmia sp!, {r4, pc}
.L_7c:
    ldr r0, _LIT3
    ldr r0, [r0]
    ldrb r0, [r0, #0x51]
    cmp r0, #0x1
    addhi r0, r2, #0x1
    strhib r0, [r1]
    movls r4, #0x0
    b .L_10c
.L_9c:
    cmp r0, #0x1
    subeq r0, r2, #0x1
    streqb r0, [r1]
    beq .L_10c
    ldr r0, _LIT3
    add r2, r2, #0x1
    ldr r0, [r0]
    ldrb r0, [r0, #0x51]
    cmp r0, r2
    strgtb r2, [r1]
    movle r4, #0x0
    b .L_10c
.L_cc:
    cmp r0, #0x1
    subeq r0, r2, #0x1
    streqb r0, [r1]
    beq .L_10c
    bl func_ov004_021ec958
    ldmia sp!, {r4, pc}
.L_e4:
    cmp r0, #0x1
    moveq r4, #0x0
    beq .L_10c
    ldr r0, _LIT1
    mov r2, #0x0
    strh r2, [r0]
    strb r2, [r1]
    bl func_ov004_021ed0f0
    mov r0, #0x0
    bl func_ov004_021f78e0
.L_10c:
    cmp r4, #0x0
    bne .L_144
    ldr r0, _LIT3
    ldr r0, [r0]
    ldrb r0, [r0, #0x59]
    cmp r0, #0x0
    ldmneia sp!, {r4, pc}
    mov r0, #0x9
    bl func_ov004_021f8be8
    ldr r0, _LIT3
    mov r1, #0x1
    ldr r0, [r0]
    strb r1, [r0, #0x59]
    ldmia sp!, {r4, pc}
.L_144:
    mov r0, #0x8
    bl func_ov004_021f8be8
    bl func_ov004_021ecbe4
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293bac
_LIT1: .word data_ov004_02293bb0
_LIT2: .word func_ov004_021ecd50
_LIT3: .word data_ov004_02293bb4
