; func_ov004_021f4e7c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022096f0
        .extern data_ov004_0220971c
        .extern data_ov004_02293bf4
        .extern func_ov004_021f86a8
        .extern func_ov004_021fe1b0
        .extern func_ov004_021fe224
        .extern func_ov004_021fe7a8
        .global func_ov004_021f4e7c
        .arm
func_ov004_021f4e7c:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0xc
    mov r9, #0x0
    ldr r4, _LIT0
    ldr r5, _LIT1
    str r9, [sp]
    str r9, [sp, #0x4]
    mov fp, #0x11
    mov r7, #0x1
    mvn r6, #0x0
    mov r8, #0x3
.L_2c:
    mov r0, r9
    bl func_ov004_021f86a8
    mov sl, r0
    cmp sl, #0xff
    moveq sl, r8
    beq .L_a0
    ldr r0, [sp]
    mov r1, fp
    mov r2, r7
    bl func_ov004_021fe7a8
    ldr r1, [r4]
    add r3, r9, #0x3
    add r1, r1, r9, lsl #0x2
    str r0, [r1, #0x10]
    mov r2, r3, lsl #0x2
    ldr r0, [r4]
    add r3, r5, r3, lsl #0x2
    add r0, r0, r9, lsl #0x2
    ldrh r2, [r5, r2]
    ldrh r3, [r3, #0x2]
    ldr r0, [r0, #0x10]
    mov r1, r6
    bl func_ov004_021fe224
    ldr r0, [r4]
    mov r1, r6
    add r0, r0, r9, lsl #0x2
    ldr r0, [r0, #0x10]
    mov r2, r8
    bl func_ov004_021fe1b0
.L_a0:
    ldr r0, _LIT2
    mov r2, r7
    ldrb r1, [r0, sl]
    ldr r0, [sp, #0x4]
    bl func_ov004_021fe7a8
    ldr r1, [r4]
    mov r2, r9, lsl #0x2
    add r1, r1, r9, lsl #0x2
    str r0, [r1, #0x4]
    ldr r0, [r4]
    add r3, r5, r9, lsl #0x2
    add r0, r0, r9, lsl #0x2
    ldrh r2, [r5, r2]
    ldrh r3, [r3, #0x2]
    ldr r0, [r0, #0x4]
    mov r1, r6
    bl func_ov004_021fe224
    ldr r0, [r4]
    mov r1, r6
    add r0, r0, r9, lsl #0x2
    ldr r0, [r0, #0x4]
    mov r2, r8
    bl func_ov004_021fe1b0
    add r9, r9, #0x1
    cmp r9, #0x3
    blt .L_2c
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov004_02293bf4
_LIT1: .word data_ov004_0220971c
_LIT2: .word data_ov004_022096f0
