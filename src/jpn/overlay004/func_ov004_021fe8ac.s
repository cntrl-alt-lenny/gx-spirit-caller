; func_ov004_021fe8ac - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022097d8
        .extern data_ov004_022097dc
        .extern data_ov004_02293a20
        .extern func_0208bcf8
        .extern func_0208e254
        .extern func_ov004_0220084c
        .global func_ov004_021fe8ac
        .arm
func_ov004_021fe8ac:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x8
    ldr r3, _LIT0
    ldr r2, _LIT1
    ldrb r8, [r3]
    ldrb r7, [r3, #0x1]
    ldrb r6, [r3, #0x2]
    ldrb lr, [r3, #0x3]
    ldrb ip, [r2]
    ldrb r5, [r2, #0x1]
    ldrb r3, [r2, #0x2]
    ldrb r2, [r2, #0x3]
    strb r5, [sp, #0x5]
    mov r4, r1
    strb r8, [sp]
    strb r7, [sp, #0x1]
    strb r6, [sp, #0x2]
    strb lr, [sp, #0x3]
    strb ip, [sp, #0x4]
    strb r3, [sp, #0x6]
    strb r2, [sp, #0x7]
    ldrsh r1, [r4, #0x4]
    mov r5, r0
    add r0, r1, #0x1
    strh r0, [r4, #0x4]
    ldrsh r0, [r4, #0x4]
    ldrh r1, [r4, #0x6]
    mov r0, r0, lsl #0x4
    bl func_0208bcf8
    ldrb r3, [r4, #0x8]
    add r2, sp, #0x0
    mov r1, r0
    ldrb r2, [r2, r3]
    ands r0, r2, #0x1
    rsbne r1, r1, #0x10
    ands r0, r2, #0x10
    ldr r0, _LIT2
    rsbne r1, r1, #0x0
    ldr r0, [r0]
    cmp r4, r0
    bne .L_b0
    ldr r0, _LIT3
    bl func_0208e254
    b .L_b8
.L_b0:
    ldr r0, _LIT4
    bl func_0208e254
.L_b8:
    ldrsh r1, [r4, #0x4]
    ldrh r0, [r4, #0x6]
    cmp r1, r0
    addlt sp, sp, #0x8
    ldmltia sp!, {r4, r5, r6, r7, r8, pc}
    ldr r0, _LIT2
    ldr r0, [r0]
    cmp r4, r0
    bne .L_f4
    ldrb r2, [r4, #0x8]
    add r1, sp, #0x4
    ldr r0, _LIT3
    ldrsb r1, [r1, r2]
    bl func_0208e254
    b .L_108
.L_f4:
    ldrb r2, [r4, #0x8]
    add r1, sp, #0x4
    ldr r0, _LIT4
    ldrsb r1, [r1, r2]
    bl func_0208e254
.L_108:
    mov r2, #0x0
    mov r1, r5
    mov r0, #0x1
    strb r2, [r4, #0x9]
    bl func_ov004_0220084c
    add sp, sp, #0x8
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word data_ov004_022097dc
_LIT1: .word data_ov004_022097d8
_LIT2: .word data_ov004_02293a20
_LIT3: .word 0x04001050
_LIT4: .word 0x04000050
