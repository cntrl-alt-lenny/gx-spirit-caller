; func_ov004_021f7508 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02209884
        .extern data_ov004_02293c28
        .extern func_ov004_021f7314
        .extern func_ov004_021ffae8
        .global func_ov004_021f7508
        .arm
func_ov004_021f7508:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    add r0, sp, #0x0
    bl func_ov004_021ffae8
    ldr r0, _LIT0
    ldr r2, _LIT1
    ldr ip, [r0]
    ldrh r1, [sp, #0x2]
    ldrb r3, [ip, #0x1b]
    ldrh r0, [ip, #0x12]
    ldrb r2, [r2, r3]
    sub r1, r1, r0
    mov r0, r2, lsr #0x1
    subs r0, r1, r0
    movmi r0, #0x0
    bmi .L_50
    ldrb r1, [ip, #0x19]
    sub r1, r1, r2
    cmp r0, r1
    movge r0, r1
.L_50:
    bl func_ov004_021f7314
    ldr r0, _LIT0
    mov r1, #0x3
    ldr r0, [r0]
    strb r1, [r0, #0x1d]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c28
_LIT1: .word data_ov004_02209884
