; func_ov004_021f0ec4 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293974
        .extern func_02094500
        .extern func_ov004_021fec64
        .extern func_ov004_022004e0
        .global func_ov004_021f0ec4
        .arm
func_ov004_021f0ec4:
    stmdb sp!, {r4, r5, r6, lr}
    sub sp, sp, #0x30
    mov r6, r0
    mov r4, r1
    add r0, sp, #0xc
    mov r1, #0x0
    mov r2, #0x22
    bl func_02094500
    mov r0, r6
    mov r1, #0x20
    bl func_ov004_022004e0
    mov r5, r0
    cmp r5, #0x10
    movle lr, r5
    movgt lr, #0x10
    cmp lr, #0x0
    mov ip, #0x0
    ble .L_74
    ldr r2, _LIT0
    add r1, sp, #0xc
.L_50:
    ldrb r3, [r6, ip]
    cmp r3, #0x20
    moveq r0, ip, lsl #0x1
    streqh r2, [r1, r0]
    movne r0, ip, lsl #0x1
    add ip, ip, #0x1
    strneh r3, [r1, r0]
    cmp ip, lr
    blt .L_50
.L_74:
    mov r0, #0x1d
    mul r0, r4, r0
    mov r1, #0x8
    add r4, r0, #0x2
    str r1, [sp]
    add r0, sp, #0xc
    str r0, [sp, #0x4]
    mov r1, #0x1
    str r1, [sp, #0x8]
    ldr r0, _LIT1
    cmp r5, #0x10
    ldr r0, [r0]
    addle r4, r4, #0x5
    ldr r0, [r0, #0x14]
    mov r2, r4
    mov r1, #0x48
    mov r3, #0x2
    bl func_ov004_021fec64
    cmp r5, #0x10
    addle sp, sp, #0x30
    ldmleia sp!, {r4, r5, r6, pc}
    add r0, sp, #0xc
    mov r1, #0x0
    mov r2, #0x22
    bl func_02094500
    sub ip, r5, #0x10
    cmp ip, #0x0
    mov r5, #0x0
    ble .L_118
    ldr r2, _LIT0
    add r1, sp, #0xc
.L_f0:
    add r0, r5, #0x10
    ldrb r3, [r6, r0]
    cmp r3, #0x20
    moveq r0, r5, lsl #0x1
    streqh r2, [r1, r0]
    movne r0, r5, lsl #0x1
    add r5, r5, #0x1
    strneh r3, [r1, r0]
    cmp r5, ip
    blt .L_f0
.L_118:
    mov r1, #0x8
    str r1, [sp]
    add r0, sp, #0xc
    str r0, [sp, #0x4]
    mov r1, #0x1
    str r1, [sp, #0x8]
    ldr r0, _LIT1
    add r2, r4, #0xc
    ldr r0, [r0]
    mov r1, #0x48
    ldr r0, [r0, #0x14]
    mov r3, #0x2
    bl func_ov004_021fec64
    add sp, sp, #0x30
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word 0x0000e01d
_LIT1: .word data_ov004_02293974
