; func_ov004_021f7dd4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939d0
        .extern func_020443d4
        .extern func_02094500
        .extern func_020a662c
        .extern func_ov004_021ff6cc
        .extern func_ov004_021ff740
        .global func_ov004_021f7dd4
        .arm
func_ov004_021f7dd4:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, lr}
    sub sp, sp, #0x14
    ldr r1, _LIT0
    mov r7, r0
    ldr r0, [r1]
    mov r4, #0x0
    add r2, r0, r7, lsl #0x8
    ldrb r6, [r2, #0xe7]
    mov r3, #0x1
    add r0, sp, #0x4
    mov r1, r4
    mov r2, #0x10
    mov r5, r3, lsl r7
    bl func_02094500
    add r0, sp, #0x4
    mov r2, #0x1
    str r2, [r0, r7, lsl #0x2]
    cmp r7, #0x2
    bgt .L_e0
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r1, [r0, #0xef]
    ands r1, r1, r5
    movne r4, r2
    cmp r6, #0xff
    bne .L_a4
    cmp r4, #0x0
    beq .L_a4
    ldrb r2, [r0, #0xef]
    mvn r3, r5
    ldr r1, _LIT0
    and r2, r2, r3
    strb r2, [r0, #0xef]
    ldr r2, [r1]
    mov r0, #0x1
    ldrb r1, [r2, #0x1ef]
    and r1, r1, r3
    strb r1, [r2, #0x1ef]
    str r0, [sp, #0x8]
    str r0, [sp, #0x4]
    b .L_e0
.L_a4:
    cmp r6, #0xff
    beq .L_e0
    cmp r4, #0x0
    bne .L_e0
    ldrb r3, [r0, #0xef]
    ldr r1, _LIT0
    mov r2, #0x1
    orr r3, r3, r5
    strb r3, [r0, #0xef]
    ldr r1, [r1]
    ldrb r0, [r1, #0x1ef]
    orr r0, r0, r5
    strb r0, [r1, #0x1ef]
    str r2, [sp, #0x8]
    str r2, [sp, #0x4]
.L_e0:
    mov r7, #0x0
    mov r6, r7
    ldr r9, _LIT0
    add r5, sp, #0x4
    mov r4, #0xfe
    ldr r8, _LIT1
.L_f8:
    ldr r0, [r5, r7, lsl #0x2]
    cmp r0, #0x0
    beq .L_124
    ldr r1, [r9]
    mov r2, r4
    add r0, r1, r8
    add r1, r1, r6
    bl func_020a662c
    ldr r1, [r9]
    add r1, r1, r7, lsl #0x8
    strh r0, [r1, #0xfe]
.L_124:
    add r7, r7, #0x1
    cmp r7, #0x4
    add r6, r6, #0x100
    blt .L_f8
    mov r0, #0x100
    mov r1, #0x20
    bl func_ov004_021ff740
    mov r2, r0
    ldr r0, _LIT0
    add r1, sp, #0x4
    ldr r0, [r0]
    str r2, [sp]
    bl func_020443d4
    add r0, sp, #0x0
    bl func_ov004_021ff6cc
    add sp, sp, #0x14
    ldmia sp!, {r4, r5, r6, r7, r8, r9, pc}
_LIT0: .word data_ov004_022939d0
_LIT1: .word 0x000004f8
