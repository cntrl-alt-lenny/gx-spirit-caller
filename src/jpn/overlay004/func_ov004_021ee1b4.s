; func_ov004_021ee1b4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022092e4
        .extern data_ov004_022092e8
        .extern data_ov004_022092fc
        .extern data_ov004_02293958
        .extern func_ov004_021feb4c
        .extern func_ov004_021fec14
        .extern func_ov004_021fec2c
        .global func_ov004_021ee1b4
        .arm
func_ov004_021ee1b4:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0x1c
    add r0, sp, #0x10
    mov r1, #0x0
    strh r1, [r0]
    strh r1, [r0, #0x2]
    strh r1, [r0, #0x4]
    strh r1, [r0, #0x6]
    ldr r2, _LIT0
    ldr r0, _LIT1
    ldrb r4, [r2]
    ldrh r3, [r0]
    ldrh r2, [r0, #0x2]
    ldr r0, _LIT2
    strh r4, [sp, #0x12]
    ldr r0, [r0]
    strh r3, [sp, #0x14]
    strh r2, [sp, #0x16]
    ldr r0, [r0]
    bl func_ov004_021fec14
    mov r9, #0x0
    ldr r0, _LIT0
    ldr r6, _LIT3
    ldrb r8, [r0, #0x1]
    ldr fp, _LIT4
    mov sl, r9
    strh r9, [sp, #0x1a]
    mov r7, r9
    mov r5, #0x2
    mov r4, #0x480
.L_78:
    ldr r0, _LIT2
    cmp r9, #0x10
    ldr r0, [r0]
    moveq sl, r7
    streqh r8, [sp, #0x12]
    add r1, r0, r9
    ldrb r1, [r1, #0x8]
    ldrb r2, [fp, sl]
    cmp r1, #0x20
    streqh r6, [sp, #0x18]
    strneh r1, [sp, #0x18]
    ldrh r1, [sp, #0x16]
    strh r2, [sp, #0x10]
    str r1, [sp]
    str r5, [sp, #0x4]
    str r4, [sp, #0x8]
    add r1, sp, #0x18
    str r1, [sp, #0xc]
    ldrh r1, [sp, #0x10]
    ldrh r2, [sp, #0x12]
    ldrh r3, [sp, #0x14]
    ldr r0, [r0]
    bl func_ov004_021fec2c
    add r9, r9, #0x1
    cmp r9, #0x20
    add sl, sl, #0x1
    blt .L_78
    ldr r0, _LIT2
    ldr r0, [r0]
    ldr r0, [r0]
    bl func_ov004_021feb4c
    add sp, sp, #0x1c
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov004_022092e4
_LIT1: .word data_ov004_022092e8
_LIT2: .word data_ov004_02293958
_LIT3: .word 0x0000e01d
_LIT4: .word data_ov004_022092fc
