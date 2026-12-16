; func_ov000_021b33f8 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .global func_ov000_021b33f8
        .arm
func_ov000_021b33f8:
    stmdb sp!, {r0, r1, r2, r3}
    add r1, sp, #0x4
    mov r3, r0
    ldmia r1, {r0, r1, r2}
    stmia r3, {r0, r1, r2}
    add sp, sp, #0x10
    bx lr
