; func_ov000_021b31c0 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_ov000_021b3030
        .global func_ov000_021b31c0
        .arm
func_ov000_021b31c0:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x28
    mov r4, r0
    mov lr, r1
    mov r3, r2
    mov ip, #0x1
    add r0, sp, #0x4
    mov r1, r4
    mov r2, lr
    str ip, [sp]
    bl func_ov000_021b3030
    add sp, sp, #0x28
    ldmia sp!, {r4, pc}
