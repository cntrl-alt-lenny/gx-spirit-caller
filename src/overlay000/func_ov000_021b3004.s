; func_ov000_021b3004 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_02006c0c
        .extern func_ov000_021b2f98
        .global func_ov000_021b3004
        .arm
func_ov000_021b3004:
    stmdb sp!, {lr}
    sub sp, sp, #0x24
    mov r1, r0
    add r0, sp, #0x0
    bl func_ov000_021b2f98
    add r0, sp, #0x0
    mov r1, #0x4
    mov r2, #0x0
    bl func_02006c0c
    add sp, sp, #0x24
    ldmia sp!, {pc}
