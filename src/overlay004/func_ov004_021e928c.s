; func_ov004_021e928c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e91cc
        .extern func_ov004_021e9244
        .extern func_ov004_021e9248
        .global func_ov004_021e928c
        .arm
func_ov004_021e928c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e9248
    bl func_ov004_021e9244
    bl func_ov004_021e91cc
    add sp, sp, #0x4
    ldmia sp!, {pc}
