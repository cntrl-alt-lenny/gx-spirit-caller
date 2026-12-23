; func_ov004_021e5bf8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220900c
        .extern data_ov004_02209014
        .extern data_ov004_02209018
        .extern data_ov004_02209020
        .extern data_ov004_0220a660
        .extern data_ov004_02293b1c
        .extern func_ov004_021e4b78
        .extern func_ov004_021e5ab4
        .extern func_ov004_021fe1b0
        .extern func_ov004_021fe3b8
        .extern func_ov004_021fe510
        .extern func_ov004_021fe7a8
        .extern func_ov004_021fe7f0
        .extern func_ov004_021fee8c
        .extern func_ov004_021ff340
        .extern func_ov004_021ff97c
        .extern func_ov004_02200b60
        .global func_ov004_021e5bf8
        .arm
func_ov004_021e5bf8:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0x44
    add r2, sp, #0x34
    mov r1, #0x0
    strh r1, [r2]
    strh r1, [r2, #0x2]
    strh r1, [r2, #0x4]
    strh r1, [r2, #0x6]
    ldr r0, _LIT0
    mov r1, #0x4
    ldrh r3, [r0]
    ldrh r2, [r0, #0x2]
    mov r0, #0x128
    strh r3, [sp, #0x38]
    strh r2, [sp, #0x3a]
    bl func_ov004_021ff97c
    ldr r8, _LIT1
    mov r6, #0x0
    mov r1, #0xff
    str r0, [r8]
    strb r1, [r0, #0x11c]
    ldr r0, [r8]
    mov r1, #0x1
    strb r6, [r0, #0x121]
    ldr r0, [r8]
    ldr r7, _LIT2
    strb r1, [r0, #0x123]
    ldr r0, [r8]
    mov r5, r6
    strb r1, [r0, #0x124]
    mov r4, #0x34
.L_7c:
    mov r0, r5
    mov r1, r4
    bl func_ov004_021fe7f0
    ldr r1, [r8]
    add r1, r1, r6, lsl #0x2
    str r0, [r1, #0x30]
    ldr r0, [r8]
    add r0, r0, r6, lsl #0x2
    ldr r1, [r0, #0x30]
    ldr r0, [r1]
    and r0, r0, r7
    orr r0, r0, #0x200
    str r0, [r1]
    ldr r0, [r8]
    add r0, r0, r6, lsl #0x2
    ldr r1, [r0, #0x30]
    add r6, r6, #0x1
    ldrh r0, [r1, #0x4]
    cmp r6, #0x2f
    bic r0, r0, #0xc00
    orr r0, r0, #0xc00
    strh r0, [r1, #0x4]
    blt .L_7c
    ldr r6, _LIT3
    mov r5, #0x0
    ldr r8, _LIT1
    mov r4, r5
    ldr r7, _LIT2
.L_ec:
    ldrb r1, [r6]
    mov r0, r4
    bl func_ov004_021fe7f0
    ldr r1, [r8]
    add r6, r6, #0x1
    add r1, r1, r5, lsl #0x2
    str r0, [r1, #0xec]
    ldr r0, [r8]
    add r0, r0, r5, lsl #0x2
    ldr r1, [r0, #0xec]
    ldr r0, [r1]
    and r0, r0, r7
    orr r0, r0, #0x200
    str r0, [r1]
    ldr r0, [r8]
    add r0, r0, r5, lsl #0x2
    ldr r1, [r0, #0xec]
    add r5, r5, #0x1
    ldrh r0, [r1, #0x4]
    cmp r5, #0x4
    bic r0, r0, #0xc00
    orr r0, r0, #0xc00
    strh r0, [r1, #0x4]
    blt .L_ec
    ldr sl, _LIT4
    mov r9, #0x0
    ldr r4, _LIT1
    mov fp, r9
    str r9, [sp, #0x1c]
    mov r8, #0x1
    mvn r7, #0x0
    mov r6, #0x200
    mov r5, #0x3
.L_170:
    ldrb r1, [sl]
    mov r0, fp
    mov r2, r8
    bl func_ov004_021fe7a8
    ldr r2, [r4]
    ldr r3, [sp, #0x1c]
    add r2, r2, r9, lsl #0x2
    str r0, [r2, #0xfc]
    ldr r0, [r4]
    mov r1, r7
    add r0, r0, r9, lsl #0x2
    ldr r0, [r0, #0xfc]
    mov r2, r6
    bl func_ov004_021fe3b8
    ldr r0, [r4]
    mov r1, r7
    add r0, r0, r9, lsl #0x2
    ldr r0, [r0, #0xfc]
    mov r2, r5
    bl func_ov004_021fe1b0
    add r9, r9, #0x1
    add sl, sl, #0x1
    cmp r9, #0x2
    blt .L_170
    ldr r1, _LIT5
    mov r7, #0x0
    ldrh r0, [r1, #0x2]
    ldr fp, _LIT6
    ldr r4, _LIT1
    str r0, [sp, #0x10]
    ldrh r0, [r1]
    strh r7, [sp, #0x42]
    str r7, [sp, #0x2c]
    str r0, [sp, #0x14]
    mov r0, #0x1
    str r7, [sp, #0x24]
    str r7, [sp, #0x28]
    str r7, [sp, #0x20]
    mov r6, #0x2
    mov r5, #0x480
    str r0, [sp, #0x30]
.L_214:
    ldr r9, [sp, #0x20]
    mov r0, r9
    str r0, [sp, #0x18]
.L_220:
    add r0, sp, #0x3c
    str r0, [sp]
    ldr r0, [sp, #0x24]
    ldr r1, [sp, #0x14]
    ldr r2, [sp, #0x10]
    str r0, [sp, #0x4]
    mov r3, r0
    bl func_ov004_021ff340
    ldr r1, [r4]
    ldr sl, [sp, #0x18]
    add r1, r1, r7, lsl #0x4
    str r0, [r1, r9, lsl #0x2]
    ldr r0, [sp, #0x28]
    strh r0, [sp, #0x34]
    mov r8, r0
.L_25c:
    ldr r1, [fp, r7, lsl #0x2]
    mov r0, sl, lsl #0x1
    ldrh r2, [r1, r0]
    ldrh r1, [sp, #0x3a]
    mov r0, r7, lsl #0x4
    strh r2, [sp, #0x40]
    str r1, [sp]
    str r6, [sp, #0x4]
    add r2, r0, r9, lsl #0x2
    str r5, [sp, #0x8]
    add r0, sp, #0x40
    str r0, [sp, #0xc]
    ldr r0, [r4]
    ldrh r1, [sp, #0x34]
    ldr r0, [r0, r2]
    ldrh r2, [sp, #0x36]
    ldrh r3, [sp, #0x38]
    bl func_ov004_021fee8c
    ldrh r0, [sp, #0x34]
    add r8, r8, #0x1
    cmp r8, #0xc
    add r0, r0, #0x12
    add sl, sl, #0x1
    strh r0, [sp, #0x34]
    blt .L_25c
    cmp r7, #0x0
    bne .L_2e4
    ldr r0, [sp, #0x2c]
    ldr r1, [sp, #0x3c]
    ldr r2, [sp, #0x30]
    bl func_ov004_021fe510
    ldr r1, [r4]
    add r1, r1, r9, lsl #0x2
    str r0, [r1, #0x104]
.L_2e4:
    ldr r0, [sp, #0x18]
    add r9, r9, #0x1
    add r0, r0, #0xc
    str r0, [sp, #0x18]
    cmp r9, #0x4
    blt .L_220
    add r7, r7, #0x1
    cmp r7, #0x3
    blt .L_214
    mov r0, #0x0
    mov r1, #0x40
    mov r2, #0x1
    bl func_ov004_021fe7a8
    ldr r3, _LIT1
    mvn r1, #0x0
    ldr r4, [r3]
    mov r2, #0x200
    str r0, [r4, #0x114]
    ldr r0, [r3]
    mov r3, #0x0
    ldr r0, [r0, #0x114]
    bl func_ov004_021fe3b8
    ldr r0, _LIT1
    mvn r1, #0x0
    ldr r0, [r0]
    mov r2, #0x2
    ldr r0, [r0, #0x114]
    bl func_ov004_021fe1b0
    mov r0, #0x0
    ldr r1, _LIT7
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200b60
    ldr r3, _LIT1
    mov r1, #0x0
    ldr r4, [r3]
    mov r2, #0xc0
    str r0, [r4, #0x118]
    ldr r0, [r3]
    ldrb r0, [r0, #0x11d]
    bl func_ov004_021e4b78
    add sp, sp, #0x44
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov004_02209020
_LIT1: .word data_ov004_02293b1c
_LIT2: .word 0xc1fffcff
_LIT3: .word data_ov004_02209014
_LIT4: .word data_ov004_0220900c
_LIT5: .word data_ov004_02209018
_LIT6: .word data_ov004_0220a660
_LIT7: .word func_ov004_021e5ab4
