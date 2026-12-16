; func_ov000_021b0e74 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern OS_SPrintf
        .extern data_02104f4c
        .extern data_ov000_021b5744
        .extern data_ov000_021b68c8
        .extern data_ov000_021b68cc
        .global func_ov000_021b0e74
        .arm
func_ov000_021b0e74:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, lr}
    sub sp, sp, #0x20
    ldr r5, _LIT0
    add r4, sp, #0x0
    movs r9, r0
    mov r8, r1
    ldmia r5!, {r0, r1, r2, r3}
    stmia r4!, {r0, r1, r2, r3}
    ldmia r5, {r0, r1, r2, r3}
    stmia r4, {r0, r1, r2, r3}
    movmi r9, #0x0
    bmi .L_38
    cmp r9, #0x5f
    movgt r9, #0x0
.L_38:
    cmp r9, #0x37
    add r4, sp, #0x0
    bne .L_90
    ldr r5, _LIT1
    ldr r6, _LIT2
    ldr sl, _LIT3
    mov r7, #0x0
.L_54:
    ldr r0, [sl, #0x4]
    add r1, r4, r7, lsl #0x2
    mov r0, r0, lsl #0x1d
    movs r0, r0, lsr #0x1d
    movne r3, r6
    ldr r0, [r8, r7, lsl #0x2]
    ldr r1, [r1, #0x10]
    moveq r3, r5
    mov r2, r9
    bl OS_SPrintf
    add r7, r7, #0x1
    cmp r7, #0x4
    blt .L_54
    add sp, sp, #0x20
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, pc}
.L_90:
    mov r5, #0x0
.L_94:
    ldr r0, [r8, r5, lsl #0x2]
    ldr r1, [r4, r5, lsl #0x2]
    mov r2, r9
    bl OS_SPrintf
    add r5, r5, #0x1
    cmp r5, #0x4
    blt .L_94
    add sp, sp, #0x20
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, pc}
_LIT0: .word data_ov000_021b5744
_LIT1: .word data_ov000_021b68cc
_LIT2: .word data_ov000_021b68c8
_LIT3: .word data_02104f4c
