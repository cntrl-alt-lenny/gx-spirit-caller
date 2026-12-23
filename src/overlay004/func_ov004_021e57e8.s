; func_ov004_021e57e8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e4e24
        .extern func_ov004_021e50a4
        .extern func_ov004_021e5318
        .extern func_ov004_021e5600
        .global func_ov004_021e57e8
        .arm
func_ov004_021e57e8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e5600
    bl func_ov004_021e5318
    bl func_ov004_021e50a4
    bl func_ov004_021e4e24
    add sp, sp, #0x4
    ldmia sp!, {pc}
