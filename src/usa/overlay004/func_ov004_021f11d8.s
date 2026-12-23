; func_ov004_021f11d8 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293974
        .extern func_ov004_021f1020
        .extern func_ov004_021f1144
        .extern func_ov004_021f88a0
        .global func_ov004_021f11d8
        .arm
func_ov004_021f11d8:
    stmdb sp!, {r4, r5, r6, lr}
    mov r4, r0
    mov r6, r1
    bl func_ov004_021f88a0
    cmp r4, #0x8
    addls pc, pc, r4, lsl #0x2
    b .L_134
    b .L_40
    b .L_40
    b .L_5c
    b .L_a8
    b .L_a8
    b .L_a8
    b .L_c0
    b .L_11c
    b .L_11c
.L_40:
    mov r5, #0x0
    mov r0, r5
    mov r4, r5
    bl func_ov004_021f1144
    cmp r0, #0x0
    moveq r4, #0x2
    b .L_13c
.L_5c:
    ldr r2, _LIT0
    ldrb r0, [r0, #0xf5]
    ldr r3, [r2]
    mov r1, #0x0
    ldrb r2, [r3, #0x4]
    cmp r0, #0x0
    movne r5, #0x1
    movne r0, #0x4
    moveq r5, #0x2
    moveq r0, #0x3
    cmp r2, #0x0
    mov r4, r1
    ldrb r2, [r3, #0x5]
    movne r4, #0x1
    cmp r2, #0x0
    movne r1, #0x1
    mov r2, r6
    bl func_ov004_021f1020
    b .L_13c
.L_a8:
    ldrb r0, [r0, #0xf5]
    mov r5, #0x0
    cmp r0, #0x0
    movne r4, #0x2
    moveq r4, r5
    b .L_13c
.L_c0:
    ldrb r2, [r0, #0xf6]
    mov r1, #0x0
    mov r4, r1
    cmp r2, #0x0
    movne r5, #0x1
    movne r0, #0x4
    bne .L_f0
    ldrb r0, [r0, #0xf5]
    mov r5, #0x2
    cmp r0, #0x0
    moveq r4, #0x2
    mov r0, #0x3
.L_f0:
    ldr r2, _LIT0
    ldr r3, [r2]
    ldrb r2, [r3, #0x6]
    cmp r2, #0x0
    ldrb r2, [r3, #0x7]
    movne r4, #0x1
    cmp r2, #0x0
    movne r1, #0x1
    mov r2, r6
    bl func_ov004_021f1020
    b .L_13c
.L_11c:
    ldrb r0, [r0, #0xf6]
    mov r5, #0x0
    cmp r0, #0x0
    movne r4, #0x2
    moveq r4, r5
    b .L_13c
.L_134:
    mov r5, #0x0
    mov r4, #0x2
.L_13c:
    mov r0, r5
    mov r1, r4
    mov r2, r6
    bl func_ov004_021f1020
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov004_02293974
