; func_ov004_021e4964 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02208dc4
        .extern data_ov004_02208dcc
        .extern data_ov004_02208dd4
        .extern data_ov004_02208de4
        .extern data_ov004_02208dec
        .extern data_ov004_02208e0c
        .extern data_ov004_022938bc
        .extern func_0208bca0
        .extern func_ov004_021fdfc4
        .extern func_ov004_021fe158
        .extern func_ov004_021feb7c
        .global func_ov004_021e4964
        .arm
func_ov004_021e4964:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0x1c
    ldr r4, _LIT0
    ldr lr, _LIT1
    ldrb r5, [r4, #0x4]
    ldrb r9, [r4]
    ldrb r8, [r4, #0x1]
    strb r5, [sp, #0xc]
    mov r5, r1
    mov r1, #0xc
    mul r1, r5, r1
    ldrb r7, [r4, #0x2]
    ldrb r6, [r4, #0x3]
    strb r9, [sp, #0x8]
    str r1, [sp, #0x4]
    ldrb ip, [lr]
    ldrb sl, [lr, #0x1]
    ldrb r4, [lr, #0x2]
    ldrb fp, [lr, #0x3]
    ldrb r9, [lr, #0x4]
    ldr r3, _LIT2
    strb r8, [sp, #0x9]
    strb r7, [sp, #0xa]
    strb r6, [sp, #0xb]
    add r1, sp, #0x8
    ldrb lr, [r3]
    ldrb r8, [r3, #0x1]
    ldrb r7, [r3, #0x2]
    ldrb r6, [r3, #0x3]
    ldrb r3, [r3, #0x4]
    ldrb r1, [r1, r5]
    strb sl, [sp, #0xe]
    strb r4, [sp, #0xf]
    strb r9, [sp, #0x11]
    strb ip, [sp, #0xd]
    mov r4, r2
    ldr sl, [sp, #0x4]
    strb fp, [sp, #0x10]
    strb lr, [sp, #0x12]
    strb r8, [sp, #0x13]
    strb r7, [sp, #0x14]
    strb r6, [sp, #0x15]
    strb r3, [sp, #0x16]
    cmp r1, #0x0
    mov r9, #0x0
    ble .L_130
    add r1, sp, #0x8
    ldr r2, _LIT3
    ldr r3, _LIT4
    ldr fp, _LIT5
    and r8, r4, #0xff
    add r7, r1, r5
.L_d0:
    ldr r1, [r2]
    mov r6, sl, lsl #0x2
    add r1, r1, sl, lsl #0x2
    ldr lr, [r1, #0x30]
    ldr r1, _LIT6
    ldr ip, [lr]
    add r9, r9, #0x1
    and r1, ip, r1
    str r1, [lr]
    ldr r1, [r2]
    ldrh ip, [r3, r6]
    add r1, r1, sl, lsl #0x2
    ldr r6, [r1, #0x30]
    ldr r1, _LIT7
    add sl, sl, #0x1
    and r1, ip, r1
    ldr ip, [r6]
    and ip, ip, fp
    orr ip, ip, r8
    orr r1, ip, r1, lsl #0x10
    str r1, [r6]
    ldrb r1, [r7]
    cmp r9, r1
    blt .L_d0
.L_130:
    cmp r5, #0x4
    bge .L_170
    ldr r1, _LIT3
    mov r2, #0x2
    ldr r6, [r1]
    ldr r1, [sp, #0x4]
    str r2, [sp]
    add r0, r6, r0, lsl #0x4
    ldr r3, _LIT4
    mov r1, r1, lsl #0x2
    add r2, r6, r5, lsl #0x2
    ldrh r1, [r3, r1]
    ldr r3, [r2, #0x104]
    ldr r0, [r0, r5, lsl #0x2]
    mov r2, r4
    bl func_ov004_021feb7c
.L_170:
    add r0, r5, #0x3
    mov r1, #0x4
    bl func_0208bca0
    add r8, sp, #0xd
    ldrb r1, [r8, r5]
    mov r2, #0x0
    cmp r1, #0x0
    ble .L_204
    ldr r3, _LIT8
    mov r1, r0, lsl #0x2
    ldrh r3, [r3, r1]
    ldr r0, _LIT7
    and r7, r4, #0xff
    and r0, r3, r0
    mov r6, r0, lsl #0x10
    add r3, r8, r5
    ldr sl, _LIT3
    ldr r8, _LIT6
    ldr r9, _LIT5
.L_1bc:
    ldr r0, [sl]
    add r2, r2, #0x1
    add r0, r1, r0
    ldr fp, [r0, #0xec]
    ldr r0, [fp]
    and r0, r0, r8
    str r0, [fp]
    ldr r0, [sl]
    add r0, r1, r0
    ldr r0, [r0, #0xec]
    ldr fp, [r0]
    and fp, fp, r9
    orr fp, fp, r7
    orr fp, r6, fp
    str fp, [r0]
    ldrb r0, [r3]
    cmp r2, r0
    blt .L_1bc
.L_204:
    add r1, sp, #0x12
    ldrb r0, [r1, r5]
    mov r8, #0x0
    cmp r0, #0x0
    addle sp, sp, #0x1c
    ldmleia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
    add r9, r1, r5
    ldr sl, _LIT3
    ldr r5, _LIT9
    mov r6, r8
    mvn r7, #0x0
.L_230:
    ldr r0, [sl]
    mov r1, r7
    add r0, r0, r8, lsl #0x2
    ldr r0, [r0, #0xfc]
    mov r2, r6
    mov r3, r6
    bl func_ov004_021fe158
    ldr r0, [sl]
    mov r1, r8, lsl #0x2
    add r0, r0, r8, lsl #0x2
    ldrh r2, [r5, r1]
    ldr r0, [r0, #0xfc]
    mov r1, r7
    mov r3, r4
    bl func_ov004_021fdfc4
    ldrb r0, [r9]
    add r8, r8, #0x1
    cmp r8, r0
    blt .L_230
    add sp, sp, #0x1c
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov004_02208dcc
_LIT1: .word data_ov004_02208dd4
_LIT2: .word data_ov004_02208dc4
_LIT3: .word data_ov004_022938bc
_LIT4: .word data_ov004_02208e0c
_LIT5: .word 0xfe00ff00
_LIT6: .word 0xc1fffcff
_LIT7: .word 0x000001ff
_LIT8: .word data_ov004_02208dec
_LIT9: .word data_ov004_02208de4
