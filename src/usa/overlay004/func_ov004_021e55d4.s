; func_ov004_021e55d4 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e4c10
        .extern func_ov004_021e4e90
        .extern func_ov004_021e5104
        .extern func_ov004_021e53ec
        .global func_ov004_021e55d4
        .arm
func_ov004_021e55d4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e53ec
    bl func_ov004_021e5104
    bl func_ov004_021e4e90
    bl func_ov004_021e4c10
    add sp, sp, #0x4
    ldmia sp!, {pc}
