; func_ov004_021fb790 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c48
        .extern func_020939a4
        .extern func_02093bfc
        .extern func_02094688
        .extern func_020a1e3c
        .extern func_020a3e34
        .extern func_020a3f48
        .extern func_ov004_021fae20
        .extern func_ov004_021fae34
        .global func_ov004_021fb790
        .arm
func_ov004_021fb790:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x7c
    mov r5, r0
    add r0, sp, #0x28
    mov r4, r1
    bl func_020939a4
    ldrb r2, [sp, #0x4]
    ldrb r1, [sp, #0x29]
    ldrh r3, [sp, #0x40]
    bic r2, r2, #0xf
    and r1, r1, #0xf
    orr r2, r2, r1
    strb r2, [sp, #0x4]
    add r0, sp, #0x2c
    add r1, sp, #0x6
    mov r2, r3, lsl #0x1
    strb r3, [sp, #0x5]
    bl func_02094688
    ldrb r0, [sp, #0x4]
    add ip, sp, #0x1a
    mov r1, #0x0
    bic r0, r0, #0xf0
    strb r0, [sp, #0x4]
    strh r1, [ip]
    strh r1, [ip, #0x2]
    strh r1, [ip, #0x4]
    strh r1, [ip, #0x6]
    strh r1, [ip, #0x8]
    strh r1, [ip, #0xa]
    ldr r0, _LIT0
    strh r1, [ip, #0xc]
    ldr lr, [r0]
    mov r2, #0x3
    mov r3, lr
.L_88:
    ldrh r1, [ip], #0x2
    ldrh r0, [ip], #0x2
    subs r2, r2, #0x1
    strh r1, [r3], #0x2
    strh r0, [r3], #0x2
    bne .L_88
    ldrh r2, [ip]
    ldr r0, _LIT1
    add r1, lr, #0x1b000
    strh r2, [r3]
    add r0, lr, r0
    str r0, [r1, #0x140]
    mov r1, #0x2
    str r1, [sp]
    ldr r0, _LIT0
    add r1, sp, #0x4
    ldr r0, [r0]
    mov r2, r5
    add r0, r0, #0x1b000
    ldr r0, [r0, #0x140]
    mov r3, r4
    bl func_020a3f48
    cmp r0, #0x0
    beq .L_ec
    bl func_02093bfc
.L_ec:
    mov r0, #0x100
    mov r1, #0x1
    bl func_020a3e34
    ldr r0, _LIT2
    bl func_020a1e3c
    mov r0, #0x1
    bl func_ov004_021fae20
    add sp, sp, #0x7c
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293c48
_LIT1: .word 0x00010040
_LIT2: .word func_ov004_021fae34
