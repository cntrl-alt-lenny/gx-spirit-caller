; func_ov004_021ec504 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021ec3fc
        .extern func_ov004_021ec500
        .global func_ov004_021ec504
        .arm
func_ov004_021ec504:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ec3fc
    bl func_ov004_021ec500
    add sp, sp, #0x4
    ldmia sp!, {pc}
