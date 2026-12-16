; func_ov000_021b3130 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_02006c0c
        .extern func_ov000_021b30dc
        .global func_ov000_021b3130
        .arm
func_ov000_021b3130:
    stmdb sp!, {r3, r4, r5, lr}
    sub sp, sp, #0x28
    mov ip, #0x0
    mov r5, r0
    mov r4, r1
    mov lr, r2
    strb ip, [sp, #0x4]
    str r3, [sp]
    add r0, sp, #0x4
    mov r1, r5
    mov r2, r4
    mov r3, lr
    bl func_ov000_021b30dc
    cmp r0, #0x0
    addeq sp, sp, #0x28
    moveq r0, #0x0
    ldmeqia sp!, {r3, r4, r5, pc}
    add r0, sp, #0x4
    mov r1, #0x4
    mov r2, #0x0
    bl func_02006c0c
    add sp, sp, #0x28
    ldmia sp!, {r3, r4, r5, pc}
