; func_ov004_02200c90 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02209a58
        .extern data_ov004_02293cec
        .extern func_ov004_021fe9f0
        .extern func_ov004_021fea30
        .extern func_ov004_021ff9a0
        .extern func_ov004_02200204
        .extern func_ov004_02200214
        .extern func_ov004_022002c4
        .global func_ov004_02200c90
        .arm
func_ov004_02200c90:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0x4
    mov r0, #0x80
    mov r1, #0x4
    bl func_ov004_021ff9a0
    ldr r4, _LIT0
    mov sl, #0x0
    ldr r9, _LIT1
    mov r8, sl
    str r0, [r4]
    str sl, [sp]
    mov r7, #0x4
    mov fp, #0x14
    mov r6, #0xff
    mov r5, #0x1
.L_3c:
    ldr r0, [r4]
    ldrb r2, [r9]
    add r1, r0, sl, lsl #0x6
    mov r0, #0x14
    str r2, [r1, #0x34]
    ldrb r2, [r9]
    mov r1, r7
    mul r0, r2, r0
    bl func_ov004_021ff9a0
    ldr r1, [r4]
    mov r2, fp
    add r1, r1, sl, lsl #0x6
    str r0, [r1, #0x3c]
    ldr r1, [r4]
    ldrb r0, [r9]
    add r1, r1, sl, lsl #0x6
    ldr r1, [r1, #0x3c]
    bl func_ov004_021fe9f0
    ldr r1, [r4]
    str r0, [r1, sl, lsl #0x6]
    ldrb r0, [r9]
    bl func_ov004_021fea30
    ldr r1, [r4]
    add r1, r1, sl, lsl #0x6
    str r0, [r1, #0x4]
    bl func_ov004_022002c4
    ldr r1, [r4]
    add r1, r1, sl, lsl #0x6
    str r0, [r1, #0x8]
    ldr r0, [r4]
    add r1, r0, sl, lsl #0x6
    ldr r0, [sp]
    strb r0, [r1, #0x1c]
    ldr r0, [r4]
    add r0, r0, sl, lsl #0x6
    strb r6, [r0, #0x30]
    ldr r1, [r4]
    add r0, r1, sl, lsl #0x6
    add r1, r1, r8
    ldr r0, [r0, #0x8]
    add r1, r1, #0xc
    bl func_ov004_02200204
    ldr r1, [r4]
    add r0, r1, sl, lsl #0x6
    add r1, r1, r8
    ldr r0, [r0, #0x8]
    add r1, r1, #0x20
    bl func_ov004_02200214
    ldr r0, [r4]
    add r9, r9, #0x1
    add r0, r0, sl, lsl #0x6
    add sl, sl, #0x1
    strb r5, [r0, #0x38]
    add r8, r8, #0x40
    cmp sl, #0x2
    blt .L_3c
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov004_02293cec
_LIT1: .word data_ov004_02209a58
