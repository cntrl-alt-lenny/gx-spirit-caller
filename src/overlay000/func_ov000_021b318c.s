; func_ov000_021b318c - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_ov000_021b30dc
        .global func_ov000_021b318c
        .arm
func_ov000_021b318c:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x28
    mov r4, r0
    mov lr, r1
    mov ip, r2
    str r3, [sp]
    add r0, sp, #0x4
    mov r1, r4
    mov r2, lr
    mov r3, ip
    bl func_ov000_021b30dc
    add sp, sp, #0x28
    ldmia sp!, {r4, pc}
