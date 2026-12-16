; func_ov000_021b0f94 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern OS_SPrintf
        .extern data_ov000_021b572c
        .extern data_ov000_021b5764
        .extern data_ov000_021b68d0
        .extern func_02006b10
        .extern func_020aadf8
        .extern func_ov000_021b0f3c
        .global func_ov000_021b0f94
        .arm
func_ov000_021b0f94:
    stmdb sp!, {r0, r1, r2, r3}
    stmdb sp!, {r3, r4, r5, r6, r7, lr}
    sub sp, sp, #0x50
    ldr r4, _LIT0
    mov ip, r3
    ldmia r4!, {r0, r1, r2, r3}
    add r5, sp, #0x1c
    stmia r5!, {r0, r1, r2, r3}
    ldmia r4!, {r0, r1, r2, r3}
    stmia r5!, {r0, r1, r2, r3}
    ldmia r4!, {r0, r1, r2, r3}
    add r6, sp, #0x4
    ldr r7, _LIT1
    stmia r5!, {r0, r1, r2, r3}
    ldr r4, [r4]
    mov lr, r6
    str r4, [r5]
    ldmia r7!, {r0, r1, r2, r3}
    stmia r6!, {r0, r1, r2, r3}
    ldr r4, [sp, #0x7c]
    ldmia r7, {r0, r1}
    ldr r5, [sp, #0x78]
    stmia r6, {r0, r1}
    cmp ip, #0x5
    add r4, r4, r4, lsl #0x1
    addls pc, pc, ip, lsl #0x2
    b .L_ac
    b .L_ac
    b .L_84
    b .L_84
    b .L_84
    b .L_94
    b .L_94
.L_84:
    ldr r1, [lr, ip, lsl #0x2]
    mov r0, r5
    bl func_020aadf8
    b .L_1c8
.L_94:
    ldr r1, [lr, ip, lsl #0x2]
    ldr r2, [sp, #0x6c]
    ldr r3, [sp, #0x70]
    mov r0, r5
    bl OS_SPrintf
    b .L_1c8
.L_ac:
    add r0, sp, #0x68
    add r1, sp, #0x6c
    add r2, sp, #0x70
    bl func_ov000_021b0f3c
    ldr r0, [sp, #0x68]
    cmp r0, #0xff
    bne .L_d8
    ldr r1, _LIT2
    mov r0, r5
    bl OS_SPrintf
    b .L_1c8
.L_d8:
    ldr r2, [sp, #0x6c]
    ldr r3, [sp, #0x70]
    cmp r2, #0x63
    movgt r1, #0x1
    movle r1, #0x0
    add r0, sp, #0x1c
    add r1, r4, r1
    ldr r1, [r0, r1, lsl #0x2]
    mov r0, r5
    add r3, r3, #0xa
    bl OS_SPrintf
    mov r0, r5
    bl func_02006b10
    cmp r0, #0x0
    bne .L_1c8
    ldr r2, [sp, #0x6c]
    ldr r3, [sp, #0x70]
    cmp r2, #0x63
    movgt r6, #0x1
    movle r6, #0x0
    add r1, r4, #0x2
    add r0, sp, #0x1c
    add r1, r1, r6
    ldr r1, [r0, r1, lsl #0x2]
    mov r0, r5
    add r3, r3, #0xa
    bl OS_SPrintf
    mov r0, r5
    bl func_02006b10
    cmp r0, #0x0
    bne .L_1c8
    ldr r2, [sp, #0x6c]
    ldr r0, [sp, #0x70]
    cmp r2, #0x63
    movgt r3, #0x1
    add r0, r0, #0xa
    str r0, [sp]
    movle r3, #0x0
    add r1, r4, #0x4
    add r1, r1, r3
    add r0, sp, #0x1c
    ldr r1, [r0, r1, lsl #0x2]
    ldr r3, [sp, #0x68]
    mov r0, r5
    bl OS_SPrintf
    mov r0, r5
    bl func_02006b10
    cmp r0, #0x0
    bne .L_1c8
    ldr r2, [sp, #0x6c]
    add r1, r4, #0x6
    cmp r2, #0x63
    movgt r3, #0x1
    movle r3, #0x0
    add r1, r1, r3
    add r0, sp, #0x1c
    ldr r1, [r0, r1, lsl #0x2]
    ldr r3, [sp, #0x68]
    mov r0, r5
    bl OS_SPrintf
.L_1c8:
    mov r0, r5
    bl func_02006b10
    cmp r0, #0x0
    addne sp, sp, #0x50
    ldmneia sp!, {r3, r4, r5, r6, r7, lr}
    addne sp, sp, #0x10
    bxne lr
    add r1, sp, #0x1c
    ldr r1, [r1, r4, lsl #0x2]
    mov r0, r5
    mov r2, #0x1
    mov r3, #0xa
    bl OS_SPrintf
    add sp, sp, #0x50
    ldmia sp!, {r3, r4, r5, r6, r7, lr}
    add sp, sp, #0x10
    bx lr
_LIT0: .word data_ov000_021b5764
_LIT1: .word data_ov000_021b572c
_LIT2: .word data_ov000_021b68d0
