; func_ov004_021ea8c8 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021ea864
        .extern func_ov004_021ea898
        .extern func_ov004_021ea89c
        .global func_ov004_021ea8c8
        .arm
func_ov004_021ea8c8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ea89c
    bl func_ov004_021ea898
    bl func_ov004_021ea864
    add sp, sp, #0x4
    ldmia sp!, {pc}
