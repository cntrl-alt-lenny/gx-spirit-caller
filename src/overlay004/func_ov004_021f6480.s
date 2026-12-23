; func_ov004_021f6480 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021f6378
        .extern func_ov004_021f647c
        .global func_ov004_021f6480
        .arm
func_ov004_021f6480:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f6378
    bl func_ov004_021f647c
    add sp, sp, #0x4
    ldmia sp!, {pc}
