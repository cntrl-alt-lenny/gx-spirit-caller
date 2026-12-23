; func_ov004_021ec764 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021ec65c
        .extern func_ov004_021ec760
        .global func_ov004_021ec764
        .arm
func_ov004_021ec764:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ec65c
    bl func_ov004_021ec760
    add sp, sp, #0x4
    ldmia sp!, {pc}
