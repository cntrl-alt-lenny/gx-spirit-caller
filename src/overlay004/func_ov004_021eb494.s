; func_ov004_021eb494 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021eb3e8
        .extern func_ov004_021eb44c
        .extern func_ov004_021eb450
        .global func_ov004_021eb494
        .arm
func_ov004_021eb494:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021eb450
    bl func_ov004_021eb44c
    bl func_ov004_021eb3e8
    add sp, sp, #0x4
    ldmia sp!, {pc}
