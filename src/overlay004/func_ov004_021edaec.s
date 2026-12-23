; func_ov004_021edaec - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021ed46c
        .extern func_ov004_021ed5a8
        .extern func_ov004_021ed868
        .global func_ov004_021edaec
        .arm
func_ov004_021edaec:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ed868
    bl func_ov004_021ed5a8
    bl func_ov004_021ed46c
    add sp, sp, #0x4
    ldmia sp!, {pc}
