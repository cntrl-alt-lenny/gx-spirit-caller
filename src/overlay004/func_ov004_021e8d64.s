; func_ov004_021e8d64 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e8bb0
        .extern func_ov004_021e8c10
        .extern func_ov004_021e8c14
        .global func_ov004_021e8d64
        .arm
func_ov004_021e8d64:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e8c14
    bl func_ov004_021e8c10
    bl func_ov004_021e8bb0
    add sp, sp, #0x4
    ldmia sp!, {pc}
