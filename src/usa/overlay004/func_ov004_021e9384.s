; func_ov004_021e9384 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e9320
        .extern func_ov004_021e9354
        .extern func_ov004_021e9358
        .global func_ov004_021e9384
        .arm
func_ov004_021e9384:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e9358
    bl func_ov004_021e9354
    bl func_ov004_021e9320
    add sp, sp, #0x4
    ldmia sp!, {pc}
