; func_ov004_021f58d4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021f58c8
        .extern func_ov004_021f58cc
        .extern func_ov004_021f58d0
        .global func_ov004_021f58d4
        .arm
func_ov004_021f58d4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f58d0
    bl func_ov004_021f58cc
    bl func_ov004_021f58c8
    add sp, sp, #0x4
    ldmia sp!, {pc}
