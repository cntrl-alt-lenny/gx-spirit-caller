; func_ov004_021e8b50 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021e899c
        .extern func_ov004_021e89fc
        .extern func_ov004_021e8a00
        .global func_ov004_021e8b50
        .arm
func_ov004_021e8b50:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e8a00
    bl func_ov004_021e89fc
    bl func_ov004_021e899c
    add sp, sp, #0x4
    ldmia sp!, {pc}
