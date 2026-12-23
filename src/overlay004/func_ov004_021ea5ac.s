; func_ov004_021ea5ac - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021ea5a4
        .extern func_ov004_021ea5a8
        .global func_ov004_021ea5ac
        .arm
func_ov004_021ea5ac:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ea5a8
    bl func_ov004_021ea5a4
    add sp, sp, #0x4
    ldmia sp!, {pc}
