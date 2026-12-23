; func_ov004_021ee928 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021ee760
        .extern func_ov004_021ee764
        .global func_ov004_021ee928
        .arm
func_ov004_021ee928:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ee764
    bl func_ov004_021ee760
    add sp, sp, #0x4
    ldmia sp!, {pc}
