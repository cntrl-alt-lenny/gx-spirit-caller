; func_ov004_021f5b34 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021f5b28
        .extern func_ov004_021f5b2c
        .extern func_ov004_021f5b30
        .global func_ov004_021f5b34
        .arm
func_ov004_021f5b34:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f5b30
    bl func_ov004_021f5b2c
    bl func_ov004_021f5b28
    add sp, sp, #0x4
    ldmia sp!, {pc}
