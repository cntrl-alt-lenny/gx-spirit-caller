; func_ov004_022002a0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021ff92c
        .global func_ov004_022002a0
        .arm
func_ov004_022002a0:
    stmdb sp!, {r0, r1, r2, r3}
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    add r0, sp, #0x8
    bl func_ov004_021ff92c
    add sp, sp, #0x4
    ldmia sp!, {lr}
    add sp, sp, #0x10
    bx lr
