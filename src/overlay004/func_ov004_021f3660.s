; func_ov004_021f3660 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021f3558
        .extern func_ov004_021f365c
        .global func_ov004_021f3660
        .arm
func_ov004_021f3660:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f3558
    bl func_ov004_021f365c
    add sp, sp, #0x4
    ldmia sp!, {pc}
