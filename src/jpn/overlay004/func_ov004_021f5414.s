; func_ov004_021f5414 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021f5208
        .extern func_ov004_021f5268
        .extern func_ov004_021f526c
        .global func_ov004_021f5414
        .arm
func_ov004_021f5414:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f526c
    bl func_ov004_021f5268
    bl func_ov004_021f5208
    add sp, sp, #0x4
    ldmia sp!, {pc}
