; func_ov004_021eea88 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0220930c
        .extern data_ov004_0229395c
        .extern func_020441d8
        .extern func_ov004_021e76cc
        .extern func_ov004_021f7d44
        .global func_ov004_021eea88
        .arm
func_ov004_021eea88:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x10
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldrb lr, [r1]
    ldrb ip, [r1, #0x1]
    ldrb r4, [r1, #0x2]
    ldrb r3, [r1, #0x3]
    mov r2, #0x0
    strb lr, [sp]
    ldr r0, [r0]
    strb r4, [sp, #0x2]
    add r5, sp, #0x0
    mov r1, r2
    strb ip, [sp, #0x1]
    strb r3, [sp, #0x3]
    mov lr, r2
    add r4, r0, #0x8
.L_48:
    ldrb r3, [r4, r1]
    add r8, r4, r1
    cmp r3, #0x20
    beq .L_90
    mov r7, lr
    mov r6, r5
.L_60:
    ldrb ip, [r8, r7]
    ldrb r3, [r6]
    cmp ip, r3
    addhi sp, sp, #0x10
    movhi r0, #0x0
    ldmhiia sp!, {r4, r5, r6, r7, r8, pc}
    cmp ip, r3
    bcc .L_90
    add r7, r7, #0x1
    cmp r7, #0x3
    add r6, r6, #0x1
    blt .L_60
.L_90:
    add r2, r2, #0x1
    cmp r2, #0x4
    add r1, r1, #0x3
    blt .L_48
    add r1, sp, #0x8
    add r0, r0, #0x8
    bl func_ov004_021f7d44
    add r0, sp, #0x4
    mov r1, #0x0
    bl func_ov004_021e76cc
    ldr r0, [sp, #0x4]
    cmp r0, #0x1
    bne .L_140
    mov ip, #0x0
    add r6, sp, #0x8
    mov r5, ip
    mov r3, ip
    mov r2, #0x1
.L_d8:
    mov r4, r3
.L_dc:
    cmp ip, #0x0
    beq .L_104
    rsb r0, r4, #0x7
    ldrb r1, [r6]
    mov r0, r2, lsl r0
    ands r0, r1, r0
    beq .L_118
    add sp, sp, #0x10
    mov r0, #0x0
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
.L_104:
    rsb r0, r4, #0x7
    ldrb r1, [r6]
    mov r0, r2, lsl r0
    ands r0, r1, r0
    moveq ip, r2
.L_118:
    add r4, r4, #0x1
    cmp r4, #0x8
    blt .L_dc
    add r5, r5, #0x1
    cmp r5, #0x4
    add r6, r6, #0x1
    blt .L_d8
    add sp, sp, #0x10
    mov r0, #0x1
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
.L_140:
    add r0, sp, #0x8
    bl func_020441d8
    cmp r0, #0x0
    movne r0, #0x1
    moveq r0, #0x0
    add sp, sp, #0x10
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word data_ov004_0220930c
_LIT1: .word data_ov004_0229395c
