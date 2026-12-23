; func_ov004_021eb138 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021eb03c
        .extern func_ov004_021eb134
        .global func_ov004_021eb138
        .arm
func_ov004_021eb138:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021eb03c
    bl func_ov004_021eb134
    add sp, sp, #0x4
    ldmia sp!, {pc}
