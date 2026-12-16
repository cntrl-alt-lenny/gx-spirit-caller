; func_ov000_021b3230 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern OS_SPrintf
        .extern data_020be77c
        .extern data_ov000_021c739c
        .extern data_ov000_021c73b0
        .extern data_ov000_021c73c8
        .extern data_ov000_021c9d58
        .extern func_02006b10
        .extern func_02006c0c
        .extern func_ov000_021b31f4
        .global func_ov000_021b3230
        .arm
func_ov000_021b3230:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x60
    mov r4, r0
    bl func_ov000_021b31f4
    ldr r1, _LIT0
    add r0, sp, #0x40
    ldr r4, [r1, r4, lsl #0x2]
    ldr r1, _LIT1
    mov r2, r4
    bl OS_SPrintf
    add r0, sp, #0x40
    mov r1, #0x4
    mov r2, #0x0
    bl func_02006c0c
    ldr r1, _LIT2
    str r0, [r1]
    ldr r0, _LIT3
    bl func_02006b10
    cmp r0, #0x0
    beq .L_80
    ldr r1, _LIT3
    add r0, sp, #0x20
    mov r2, r4
    bl OS_SPrintf
    add r0, sp, #0x20
    mov r1, #0x4
    mov r2, #0x0
    bl func_02006c0c
    ldr r1, _LIT2
    add sp, sp, #0x60
    str r0, [r1, #0x4]
    ldmia sp!, {r4, pc}
.L_80:
    ldr r1, _LIT4
    add r0, sp, #0x0
    mov r2, r4
    bl OS_SPrintf
    add r0, sp, #0x0
    mov r1, #0x4
    mov r2, #0x0
    bl func_02006c0c
    ldr r1, _LIT2
    str r0, [r1, #0x4]
    add sp, sp, #0x60
    ldmia sp!, {r4, pc}
_LIT0: .word data_020be77c
_LIT1: .word data_ov000_021c739c
_LIT2: .word data_ov000_021c9d58
_LIT3: .word data_ov000_021c73b0
_LIT4: .word data_ov000_021c73c8
