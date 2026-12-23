; func_ov004_021f5d38 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021f5b98
        .extern func_ov004_021f5d34
        .global func_ov004_021f5d38
        .arm
func_ov004_021f5d38:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f5b98
    bl func_ov004_021f5d34
    add sp, sp, #0x4
    ldmia sp!, {pc}
