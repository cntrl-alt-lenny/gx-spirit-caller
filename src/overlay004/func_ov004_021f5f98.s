; func_ov004_021f5f98 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021f5df8
        .extern func_ov004_021f5f94
        .global func_ov004_021f5f98
        .arm
func_ov004_021f5f98:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f5df8
    bl func_ov004_021f5f94
    add sp, sp, #0x4
    ldmia sp!, {pc}
