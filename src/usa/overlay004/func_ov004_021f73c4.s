; func_ov004_021f73c4 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02209624
        .extern data_ov004_022097f0
        .extern data_ov004_022939c8
        .extern func_ov004_021f70b4
        .extern func_ov004_021f7348
        .extern func_ov004_021f8924
        .extern func_ov004_021ff888
        .extern func_ov004_021ffa5c
        .global func_ov004_021f73c4
        .arm
func_ov004_021f73c4:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    ldr r0, _LIT0
    bl func_ov004_021ffa5c
    cmp r0, #0x0
    beq .L_9c
    add r0, sp, #0x0
    bl func_ov004_021ff888
    ldr r0, _LIT1
    ldrh r1, [sp]
    ldr r3, [r0]
    ldrh r0, [r3, #0x10]
    sub r0, r0, #0x1e
    cmp r1, r0
    blt .L_9c
    ldrh r1, [sp, #0x2]
    ldrh r0, [r3, #0x16]
    ldrb r2, [r3, #0x18]
    sub r0, r1, r0
    adds r4, r2, r0
    movmi r4, #0x0
    bmi .L_74
    ldrb r1, [r3, #0x1b]
    ldr r0, _LIT2
    ldrb r2, [r3, #0x19]
    ldrb r0, [r0, r1]
    sub r0, r2, r0
    cmp r4, r0
    movge r4, r0
.L_74:
    mov r0, r4
    bl func_ov004_021f7348
    mov r0, r4
    bl func_ov004_021f70b4
    ldr r0, _LIT1
    mov r1, #0x2
    ldr r0, [r0]
    add sp, sp, #0x8
    strb r1, [r0, #0x1d]
    ldmia sp!, {r4, pc}
.L_9c:
    bl func_ov004_021f8924
    ldr r0, _LIT1
    mov r3, #0x0
    ldr r2, [r0]
    mov r1, #0x3
    strb r3, [r2, #0x1c]
    ldr r0, [r0]
    strb r1, [r0, #0x1d]
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_022097f0
_LIT1: .word data_ov004_022939c8
_LIT2: .word data_ov004_02209624
