; func_ov004_021f8360 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02209678
        .extern data_ov004_022939d0
        .extern func_020442a8
        .extern func_020a734c
        .global func_ov004_021f8360
        .arm
func_ov004_021f8360:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    mov r3, #0x78
    ldr r5, [r1]
    add r4, r5, r0, lsl #0x8
    mov lr, r4
    add ip, r5, #0x400
.L_20:
    ldrb r2, [lr], #0x1
    ldrb r1, [lr], #0x1
    subs r3, r3, #0x1
    strb r2, [ip], #0x1
    strb r1, [ip], #0x1
    bne .L_20
    ldr r1, _LIT1
    strb r0, [r5, #0x4f4]
    add r0, r4, #0xc0
    mov r2, #0x4
    bl func_020a734c
    cmp r0, #0x0
    ldrne r0, _LIT0
    movne r1, #0x0
    ldrne r0, [r0]
    mov r2, #0x4
    strneb r1, [r0, #0x4f5]
    ldreq r0, _LIT0
    moveq r1, #0x1
    ldreq r0, [r0]
    streqb r1, [r0, #0x4f5]
    ldr r1, _LIT1
    add r0, r4, #0xc8
    bl func_020a734c
    cmp r0, #0x0
    bne .L_a0
    ldr r1, _LIT1
    add r0, r4, #0xcc
    mov r2, #0x4
    bl func_020a734c
    cmp r0, #0x0
    beq .L_b4
.L_a0:
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    strb r1, [r0, #0x4f6]
    b .L_c4
.L_b4:
    ldr r0, _LIT0
    mov r1, #0x1
    ldr r0, [r0]
    strb r1, [r0, #0x4f6]
.L_c4:
    ldr r1, _LIT0
    ldrb r0, [r4, #0xd0]
    ldr r1, [r1]
    add r1, r1, #0x4f0
    bl func_020442a8
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_022939d0
_LIT1: .word data_ov004_02209678
