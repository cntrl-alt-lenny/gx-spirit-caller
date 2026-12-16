; func_ov000_021b3474 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_02102c90
        .extern data_02104f4c
        .extern func_02001c98
        .extern func_02001d0c
        .extern func_02001d68
        .extern func_02094504
        .extern func_ov000_021b3414
        .extern func_ov000_021b342c
        .extern func_ov000_021b3458
        .global func_ov000_021b3474
        .arm
func_ov000_021b3474:
    stmdb sp!, {r3, r4, r5, lr}
    sub sp, sp, #0x10
    mov r5, r0
    bl func_ov000_021b3458
    mov r4, r0
    add r1, sp, #0xc
    add r2, sp, #0x8
    mov r0, r5
    bl func_ov000_021b342c
    ldr r1, [r5, #0x1c]
    ldr r0, _LIT0
    bic r1, r1, #0x2
    str r1, [r5, #0x1c]
    ldr r1, [sp, #0xc]
    ldr r2, [sp, #0x8]
    bl func_02001d0c
    ldr r0, _LIT1
    ldr r0, [r0, #0x4]
    mov r0, r0, lsl #0x1d
    mov r0, r0, lsr #0x1d
    bl func_02001d68
    ldr r1, [r5, #0x20]
    mov r0, r1, lsl #0x18
    mov r1, r1, lsl #0x14
    mov r0, r0, lsr #0x1c
    mov r1, r1, lsr #0x1c
    bl func_02001c98
    ldr r3, [sp, #0xc]
    ldr r2, [sp, #0x8]
    mov r0, #0x0
    mul r2, r3, r2
    mov r1, r4
    mov r2, r2, lsl #0x5
    bl func_02094504
    mov r3, #0x1
    str r3, [sp]
    ldr r1, [r5, #0x1c]
    mov r2, r4
    mov r1, r1, lsl #0x1a
    mov r1, r1, lsr #0x1c
    str r1, [sp, #0x4]
    ldr r0, _LIT0
    ldr r1, [r5, #0xc]
    ldr r4, [r5, #0x14]
    blx r4
    mov r0, r5
    mov r1, #0x1
    bl func_ov000_021b3414
    add sp, sp, #0x10
    ldmia sp!, {r3, r4, r5, pc}
_LIT0: .word data_02102c90
_LIT1: .word data_02104f4c
