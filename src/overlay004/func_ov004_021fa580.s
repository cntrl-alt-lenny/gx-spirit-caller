; func_ov004_021fa580 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02209974
        .extern data_ov004_0220998c
        .extern data_ov004_02209998
        .extern data_ov004_02209999
        .extern data_ov004_022099b0
        .extern data_ov004_02209a0c
        .extern data_ov004_02293c44
        .extern func_ov004_021fa208
        .extern func_ov004_021ff510
        .extern func_ov004_021ffc50
        .extern func_ov004_021ffd70
        .global func_ov004_021fa580
        .arm
func_ov004_021fa580:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, lr}
    sub sp, sp, #0x8
    ldr r5, _LIT0
    ldr sl, _LIT1
    ldr r0, [r5]
    mov r4, #0x0
    ldrb r1, [r0, #0x1c]
    ldrb r0, [sl, r1]
    cmp r0, #0x0
    ble .L_88
    ldr r9, _LIT2
    ldr r8, _LIT3
    ldr r7, _LIT4
    add r6, sp, #0x0
.L_38:
    add r0, r8, r1, lsl #0x1
    ldrb r0, [r4, r0]
    add r3, r9, r1, lsl #0x3
    mov r2, r6
    add r0, r3, r0, lsl #0x2
    add r1, r7, r1, lsl #0x2
    bl func_ov004_021ff510
    mov r0, r6
    bl func_ov004_021ffc50
    cmp r0, #0x0
    ldrne r0, _LIT0
    ldrne r0, [r0]
    strneb r4, [r0, #0x1b]
    bne .L_88
    ldr r0, [r5]
    add r4, r4, #0x1
    ldrb r1, [r0, #0x1c]
    ldrb r0, [sl, r1]
    cmp r4, r0
    blt .L_38
.L_88:
    mov r0, #0x1
    bl func_ov004_021ffd70
    cmp r0, #0x0
    beq .L_b4
    ldr r0, _LIT0
    ldr r1, _LIT5
    ldr r2, [r0]
    ldrb r0, [r2, #0x1c]
    mov r0, r0, lsl #0x1
    ldrsb r0, [r1, r0]
    strb r0, [r2, #0x1b]
.L_b4:
    mov r0, #0x2
    bl func_ov004_021ffd70
    cmp r0, #0x0
    beq .L_e0
    ldr r0, _LIT0
    ldr r1, _LIT6
    ldr r2, [r0]
    ldrb r0, [r2, #0x1c]
    mov r0, r0, lsl #0x1
    ldrsb r0, [r1, r0]
    strb r0, [r2, #0x1b]
.L_e0:
    ldr r0, _LIT0
    ldr r2, _LIT1
    ldr r4, [r0]
    mov r0, #0x0
    ldrb r1, [r4, #0x1c]
    ldrb r1, [r2, r1]
    cmp r1, #0x0
    ble .L_12c
    ldrsb r3, [r4, #0x1b]
.L_104:
    cmp r0, r3
    bne .L_118
    bl func_ov004_021fa208
    add sp, sp, #0x8
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, pc}
.L_118:
    ldrb r1, [r4, #0x1c]
    add r0, r0, #0x1
    ldrb r1, [r2, r1]
    cmp r0, r1
    blt .L_104
.L_12c:
    mvn r0, #0x0
    strb r0, [r4, #0x1b]
    add sp, sp, #0x8
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, pc}
_LIT0: .word data_ov004_02293c44
_LIT1: .word data_ov004_02209974
_LIT2: .word data_ov004_02209a0c
_LIT3: .word data_ov004_0220998c
_LIT4: .word data_ov004_022099b0
_LIT5: .word data_ov004_02209998
_LIT6: .word data_ov004_02209999
