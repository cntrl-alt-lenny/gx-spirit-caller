; func_ov004_021ea0b0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e9ef0
        .extern func_ov004_021e9f9c
        .extern func_ov004_021e9fa0
        .global func_ov004_021ea0b0
        .arm
func_ov004_021ea0b0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e9fa0
    bl func_ov004_021e9f9c
    bl func_ov004_021e9ef0
    add sp, sp, #0x4
    ldmia sp!, {pc}
