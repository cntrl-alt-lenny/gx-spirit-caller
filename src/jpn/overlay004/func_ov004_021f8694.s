; func_ov004_021f8694 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939d0
        .extern func_02094500
        .extern func_02094688
        .extern func_ov004_021f7d28
        .extern func_ov004_022004e0
        .global func_ov004_021f8694
        .arm
func_ov004_021f8694:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    ldr r1, _LIT0
    mov r6, r0
    ldr r0, [r1]
    mov r1, #0x0
    add r0, r0, #0x480
    mov r2, #0x10
    bl func_02094500
    mov r0, r6
    mov r1, #0x20
    bl func_ov004_022004e0
    mov r4, r0
    cmp r4, #0xa
    bgt .L_4c
    cmp r4, #0xa
    bge .L_68
    cmp r4, #0x0
    beq .L_68
    b .L_c4
.L_4c:
    cmp r4, #0x1a
    bgt .L_60
    cmp r4, #0x1a
    beq .L_68
    b .L_c4
.L_60:
    cmp r4, #0x20
    bne .L_c4
.L_68:
    ldr r0, _LIT0
    cmp r4, #0x0
    ldr r2, [r0]
    mov r5, #0x0
    ldrb r1, [r2, #0x4e6]
    bic r1, r1, #0xfc
    strb r1, [r2, #0x4e6]
    ldr r0, [r0]
    add r8, r0, #0x480
    ble .L_f0
.L_90:
    ldrb r0, [r6, r5]
    bl func_ov004_021f7d28
    add r1, r5, #0x1
    mov r7, r0
    ldrb r0, [r6, r1]
    bl func_ov004_021f7d28
    add r0, r0, r7, lsl #0x4
    add r5, r5, #0x2
    strb r0, [r8]
    cmp r5, r4
    add r8, r8, #0x1
    blt .L_90
    b .L_f0
.L_c4:
    ldr r1, _LIT0
    mov r0, r6
    ldr r5, [r1]
    mov r2, #0x10
    ldrb r3, [r5, #0x4e6]
    bic r3, r3, #0xfc
    orr r3, r3, #0x4
    strb r3, [r5, #0x4e6]
    ldr r1, [r1]
    add r1, r1, #0x480
    bl func_02094688
.L_f0:
    cmp r4, #0x5
    bgt .L_10c
    cmp r4, #0x5
    bge .L_154
    cmp r4, #0x0
    beq .L_13c
    b .L_18c
.L_10c:
    cmp r4, #0xd
    bgt .L_130
    cmp r4, #0xa
    blt .L_18c
    cmp r4, #0xa
    beq .L_154
    cmp r4, #0xd
    beq .L_170
    b .L_18c
.L_130:
    cmp r4, #0x1a
    beq .L_170
    b .L_18c
.L_13c:
    ldr r0, _LIT0
    ldr r1, [r0]
    ldrb r0, [r1, #0x4e6]
    bic r0, r0, #0x3
    strb r0, [r1, #0x4e6]
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
.L_154:
    ldr r0, _LIT0
    ldr r1, [r0]
    ldrb r0, [r1, #0x4e6]
    bic r0, r0, #0x3
    orr r0, r0, #0x1
    strb r0, [r1, #0x4e6]
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
.L_170:
    ldr r0, _LIT0
    ldr r1, [r0]
    ldrb r0, [r1, #0x4e6]
    bic r0, r0, #0x3
    orr r0, r0, #0x2
    strb r0, [r1, #0x4e6]
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
.L_18c:
    ldr r0, _LIT0
    ldr r1, [r0]
    ldrb r0, [r1, #0x4e6]
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strb r0, [r1, #0x4e6]
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word data_ov004_022939d0
