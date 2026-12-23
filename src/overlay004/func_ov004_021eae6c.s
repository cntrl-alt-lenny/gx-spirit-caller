; func_ov004_021eae6c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021eadc8
        .extern func_ov004_021eae24
        .extern func_ov004_021eae28
        .global func_ov004_021eae6c
        .arm
func_ov004_021eae6c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021eae28
    bl func_ov004_021eae24
    bl func_ov004_021eadc8
    add sp, sp, #0x4
    ldmia sp!, {pc}
