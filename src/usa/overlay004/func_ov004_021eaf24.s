; func_ov004_021eaf24 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021eae28
        .extern func_ov004_021eaf20
        .global func_ov004_021eaf24
        .arm
func_ov004_021eaf24:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021eae28
    bl func_ov004_021eaf20
    add sp, sp, #0x4
    ldmia sp!, {pc}
