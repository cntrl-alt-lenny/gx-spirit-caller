; func_ov004_021e9774 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022091d0
        .extern data_ov004_022091d8
        .extern data_ov004_0220a834
        .extern data_ov004_0220a870
        .extern data_ov004_0220a898
        .extern func_020445c0
        .extern func_02093a20
        .extern func_020aecb0
        .extern func_020b3714
        .extern func_020b3720
        .extern func_ov004_021feb4c
        .extern func_ov004_021fec2c
        .extern func_ov004_021fef2c
        .global func_ov004_021e9774
        .arm
func_ov004_021e9774:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0x6c
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021fef2c
    mov fp, r0
    add r0, sp, #0x14
    bl func_02093a20
    ldrb r1, [sp, #0x15]
    ldr r2, _LIT0
    add r0, sp, #0x40
    str r1, [sp]
    ldrb r3, [sp, #0x16]
    mov r1, #0x14
    str r3, [sp, #0x4]
    ldrb r3, [sp, #0x17]
    str r3, [sp, #0x8]
    ldrb r3, [sp, #0x18]
    str r3, [sp, #0xc]
    ldrb r3, [sp, #0x19]
    str r3, [sp, #0x10]
    ldrb r3, [sp, #0x14]
    bl func_020aecb0
    ldr r3, _LIT1
    mov r2, #0x2
    ldrh r4, [r3, #0x6]
    mov r1, #0x480
    add r0, sp, #0x40
    str r4, [sp]
    str r2, [sp, #0x4]
    str r1, [sp, #0x8]
    str r0, [sp, #0xc]
    ldrh r1, [r3]
    ldrh r2, [r3, #0x2]
    ldrh r3, [r3, #0x4]
    mov r0, fp
    bl func_ov004_021fec2c
    add r0, sp, #0x1c
    bl func_020445c0
    ldr r9, [sp, #0x1c]
    ldr sl, [sp, #0x20]
    mov r3, #0x0
    cmp sl, r3
    cmpeq r9, r3
    beq .L_174
    mov r0, r9
    mov r1, sl
    mov r2, #0xa
    bl func_020b3720
    mov r1, #0x3e8
    umull r4, r1, r0, r1
    mov r0, r9
    mov r1, sl
    mov r3, #0x0
    mov r2, #0xa
    str r4, [sp, #0x3c]
    bl func_020b3714
    mov r9, r0
    mov sl, r1
    mov r8, #0x0
    ldr r7, _LIT2
    add r5, sp, #0x30
    mov r6, r8
    mov r4, r8
.L_100:
    mov r0, r9
    mov r1, sl
    mov r2, r7
    mov r3, r6
    bl func_020b3720
    rsb r1, r8, #0x2
    str r0, [r5, r1, lsl #0x2]
    mov r0, r9
    mov r1, sl
    mov r2, r7
    mov r3, r4
    bl func_020b3714
    mov r9, r0
    mov sl, r1
    add r8, r8, #0x1
    cmp r8, #0x3
    blt .L_100
    ldr r1, [sp, #0x34]
    ldr r2, _LIT3
    str r1, [sp]
    ldr r1, [sp, #0x38]
    add r0, sp, #0x40
    str r1, [sp, #0x4]
    ldr r3, [sp, #0x3c]
    mov r1, #0x14
    str r3, [sp, #0x8]
    ldr r3, [sp, #0x30]
    bl func_020aecb0
    b .L_184
.L_174:
    ldr r2, _LIT4
    add r0, sp, #0x40
    mov r1, #0x14
    bl func_020aecb0
.L_184:
    ldr r0, _LIT5
    mov r3, #0x2
    ldrh r4, [r0, #0x6]
    mov r2, #0x480
    add r1, sp, #0x40
    str r4, [sp]
    str r3, [sp, #0x4]
    str r2, [sp, #0x8]
    str r1, [sp, #0xc]
    ldrh r1, [r0]
    ldrh r2, [r0, #0x2]
    ldrh r3, [r0, #0x4]
    mov r0, fp
    bl func_ov004_021fec2c
    mov r0, fp
    bl func_ov004_021feb4c
    add sp, sp, #0x6c
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov004_0220a834
_LIT1: .word data_ov004_022091d0
_LIT2: .word 0x00002710
_LIT3: .word data_ov004_0220a870
_LIT4: .word data_ov004_0220a898
_LIT5: .word data_ov004_022091d8
