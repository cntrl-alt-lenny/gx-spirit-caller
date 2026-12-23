; func_ov004_021e7300 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022092d4
        .extern data_ov004_022092d8
        .extern data_ov004_022092e8
        .extern data_ov004_022092ec
        .extern data_ov004_02209310
        .extern data_ov004_02209334
        .extern data_ov004_02293b20
        .extern func_ov004_021e6508
        .extern func_ov004_021e71bc
        .extern func_ov004_021fe1b0
        .extern func_ov004_021fe3b8
        .extern func_ov004_021fe510
        .extern func_ov004_021fe7a8
        .extern func_ov004_021fe7f0
        .extern func_ov004_021fee8c
        .extern func_ov004_021ff340
        .extern func_ov004_021ff97c
        .extern func_ov004_02200b60
        .global func_ov004_021e7300
        .arm
func_ov004_021e7300:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0x3c
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldrh r2, [r1, #0x4]
    ldrh r4, [r1, #0x6]
    ldrh r6, [r1]
    ldrh r5, [r1, #0x2]
    ldrh r3, [r0]
    strh r2, [sp, #0x30]
    ldrh r2, [r0, #0x2]
    strh r4, [sp, #0x32]
    mov r0, #0x6c
    mov r1, #0x4
    strh r6, [sp, #0x2c]
    strh r5, [sp, #0x2e]
    strh r3, [sp, #0x30]
    strh r2, [sp, #0x32]
    bl func_ov004_021ff97c
    ldr r8, _LIT2
    mov r1, #0x1f
    str r0, [r8]
    strb r1, [r0, #0x60]
    ldr r0, [r8]
    mov r6, #0x0
    strb r6, [r0, #0x63]
    ldr r0, [r8]
    mov r1, #0x1
    strb r1, [r0, #0x66]
    ldr r0, [r8]
    strb r1, [r0, #0x67]
    ldr r0, [r8]
    strb r1, [r0, #0x68]
    mov r5, r6
    mov r4, #0x36
    ldr r7, _LIT3
.L_90:
    mov r0, r5
    mov r1, r4
    bl func_ov004_021fe7f0
    ldr r1, [r8]
    add r1, r1, r6, lsl #0x2
    str r0, [r1, #0x10]
    ldr r0, [r8]
    add r0, r0, r6, lsl #0x2
    ldr r1, [r0, #0x10]
    ldr r0, [r1]
    and r0, r0, r7
    orr r0, r0, #0x200
    str r0, [r1]
    ldr r0, [r8]
    add r0, r0, r6, lsl #0x2
    ldr r1, [r0, #0x10]
    add r6, r6, #0x1
    ldrh r0, [r1, #0x4]
    cmp r6, #0xa
    bic r0, r0, #0xc00
    orr r0, r0, #0xc00
    strh r0, [r1, #0x4]
    blt .L_90
    ldr r6, _LIT4
    mov r5, #0x0
    ldr r8, _LIT2
    mov r4, r5
    ldr r7, _LIT3
.L_100:
    ldrb r1, [r6]
    mov r0, r4
    bl func_ov004_021fe7f0
    ldr r1, [r8]
    add r6, r6, #0x1
    add r1, r1, r5, lsl #0x2
    str r0, [r1, #0x38]
    ldr r0, [r8]
    add r0, r0, r5, lsl #0x2
    ldr r1, [r0, #0x38]
    ldr r0, [r1]
    and r0, r0, r7
    orr r0, r0, #0x200
    str r0, [r1]
    ldr r0, [r8]
    add r0, r0, r5, lsl #0x2
    ldr r1, [r0, #0x38]
    add r5, r5, #0x1
    ldrh r0, [r1, #0x4]
    cmp r5, #0x2
    bic r0, r0, #0xc00
    orr r0, r0, #0xc00
    strh r0, [r1, #0x4]
    blt .L_100
    ldr sl, _LIT5
    mov r9, #0x0
    ldr r4, _LIT2
    mov fp, r9
    str r9, [sp, #0x1c]
    mov r8, #0x1
    mvn r7, #0x0
    mov r6, #0x200
    mov r5, #0x3
.L_184:
    ldrb r1, [sl]
    mov r0, fp
    mov r2, r8
    bl func_ov004_021fe7a8
    ldr r2, [r4]
    ldr r3, [sp, #0x1c]
    add r2, r2, r9, lsl #0x2
    str r0, [r2, #0x40]
    ldr r0, [r4]
    mov r1, r7
    add r0, r0, r9, lsl #0x2
    ldr r0, [r0, #0x40]
    mov r2, r6
    bl func_ov004_021fe3b8
    ldr r0, [r4]
    mov r1, r7
    add r0, r0, r9, lsl #0x2
    ldr r0, [r0, #0x40]
    mov r2, r5
    bl func_ov004_021fe1b0
    add r9, r9, #0x1
    add sl, sl, #0x1
    cmp r9, #0x2
    blt .L_184
    ldr r1, _LIT6
    mov r8, #0x0
    ldrh r0, [r1, #0x2]
    ldr r7, _LIT7
    ldr r4, _LIT2
    str r0, [sp, #0x14]
    ldrh r0, [r1]
    str r8, [sp, #0x10]
    strh r8, [sp, #0x3a]
    str r0, [sp, #0x18]
    add fp, sp, #0x38
    str r8, [sp, #0x28]
    str r8, [sp, #0x20]
    str r8, [sp, #0x24]
    mov r6, #0x2
    mov r5, #0x480
.L_224:
    add r0, sp, #0x34
    str r0, [sp]
    ldr r0, [sp, #0x20]
    ldr r2, [sp, #0x14]
    mov r1, r0
    str r1, [sp, #0x4]
    ldr r1, [sp, #0x18]
    mov r3, r0
    bl func_ov004_021ff340
    ldr r1, [r4]
    ldr sl, [sp, #0x10]
    str r0, [r1, r8, lsl #0x2]
    ldr r0, [sp, #0x24]
    strh r0, [sp, #0x2c]
    mov r9, r0
.L_260:
    mov r0, sl, lsl #0x1
    ldrh r1, [r7, r0]
    ldrh r0, [sp, #0x32]
    strh r1, [sp, #0x38]
    str r0, [sp]
    str r6, [sp, #0x4]
    str r5, [sp, #0x8]
    str fp, [sp, #0xc]
    ldr r0, [r4]
    ldrh r1, [sp, #0x2c]
    ldr r0, [r0, r8, lsl #0x2]
    ldrh r2, [sp, #0x2e]
    ldrh r3, [sp, #0x30]
    bl func_ov004_021fee8c
    add r9, r9, #0x1
    cmp r9, #0x3
    add sl, sl, #0x1
    ldrh r0, [sp, #0x2c]
    add r0, r0, #0x20
    strh r0, [sp, #0x2c]
    blt .L_260
    ldr r0, [sp, #0x28]
    ldr r1, [sp, #0x34]
    mov r2, r0
    bl func_ov004_021fe510
    ldr r1, [sp, #0x10]
    ldr r2, [r4]
    add r1, r1, #0x3
    str r1, [sp, #0x10]
    add r1, r2, r8, lsl #0x2
    add r8, r8, #0x1
    str r0, [r1, #0x48]
    cmp r8, #0x4
    blt .L_224
    mov r0, #0x0
    mov r1, #0x44
    mov r2, #0x1
    bl func_ov004_021fe7a8
    ldr r3, _LIT2
    mvn r1, #0x0
    ldr r4, [r3]
    mov r2, #0x200
    str r0, [r4, #0x58]
    ldr r0, [r3]
    mov r3, #0x0
    ldr r0, [r0, #0x58]
    bl func_ov004_021fe3b8
    ldr r0, _LIT2
    mvn r1, #0x0
    ldr r0, [r0]
    mov r2, #0x2
    ldr r0, [r0, #0x58]
    bl func_ov004_021fe1b0
    mov r0, #0x0
    ldr r1, _LIT8
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200b60
    ldr r2, _LIT2
    mov r1, #0xc0
    ldr r2, [r2]
    str r0, [r2, #0x5c]
    mov r0, #0x0
    bl func_ov004_021e6508
    add sp, sp, #0x3c
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov004_02209310
_LIT1: .word data_ov004_022092e8
_LIT2: .word data_ov004_02293b20
_LIT3: .word 0xc1fffcff
_LIT4: .word data_ov004_022092d4
_LIT5: .word data_ov004_022092d8
_LIT6: .word data_ov004_022092ec
_LIT7: .word data_ov004_02209334
_LIT8: .word func_ov004_021e71bc
