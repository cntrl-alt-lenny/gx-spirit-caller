; func_ov004_021e6f44 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e679c
        .extern func_ov004_021e69a8
        .extern func_ov004_021e6b98
        .extern func_ov004_021e6d68
        .global func_ov004_021e6f44
        .arm
func_ov004_021e6f44:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e6d68
    bl func_ov004_021e6b98
    bl func_ov004_021e69a8
    bl func_ov004_021e679c
    add sp, sp, #0x4
    ldmia sp!, {pc}
