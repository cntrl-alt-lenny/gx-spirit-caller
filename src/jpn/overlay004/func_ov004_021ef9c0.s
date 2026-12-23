; func_ov004_021ef9c0 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021ef95c
        .extern func_ov004_021ef990
        .extern func_ov004_021ef994
        .global func_ov004_021ef9c0
        .arm
func_ov004_021ef9c0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ef994
    bl func_ov004_021ef990
    bl func_ov004_021ef95c
    add sp, sp, #0x4
    ldmia sp!, {pc}
