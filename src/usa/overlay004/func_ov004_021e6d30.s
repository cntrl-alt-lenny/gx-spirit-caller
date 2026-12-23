; func_ov004_021e6d30 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e6588
        .extern func_ov004_021e6794
        .extern func_ov004_021e6984
        .extern func_ov004_021e6b54
        .global func_ov004_021e6d30
        .arm
func_ov004_021e6d30:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e6b54
    bl func_ov004_021e6984
    bl func_ov004_021e6794
    bl func_ov004_021e6588
    add sp, sp, #0x4
    ldmia sp!, {pc}
