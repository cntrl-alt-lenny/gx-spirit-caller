; func_ov004_021ee6c8 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021ee500
        .extern func_ov004_021ee504
        .global func_ov004_021ee6c8
        .arm
func_ov004_021ee6c8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ee504
    bl func_ov004_021ee500
    add sp, sp, #0x4
    ldmia sp!, {pc}
