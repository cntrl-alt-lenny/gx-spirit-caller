; func_ov000_021b3754 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_ov000_021b42a8
        .global func_ov000_021b3754
        .arm
func_ov000_021b3754:
    stmdb sp!, {r0, r1, r2, r3}
    stmdb sp!, {r3, lr}
    ldr r2, [sp, #0x18]
    add r1, sp, #0xc
    bl func_ov000_021b42a8
    ldmia sp!, {r3, lr}
    add sp, sp, #0x10
    bx lr
