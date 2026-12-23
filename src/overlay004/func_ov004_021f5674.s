; func_ov004_021f5674 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021f5468
        .extern func_ov004_021f54c8
        .extern func_ov004_021f54cc
        .global func_ov004_021f5674
        .arm
func_ov004_021f5674:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f54cc
    bl func_ov004_021f54c8
    bl func_ov004_021f5468
    add sp, sp, #0x4
    ldmia sp!, {pc}
