; func_ov004_021ef6d0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021ef2ec
        .extern func_ov004_021ef38c
        .global func_ov004_021ef6d0
        .arm
func_ov004_021ef6d0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ef38c
    bl func_ov004_021ef2ec
    add sp, sp, #0x4
    ldmia sp!, {pc}
