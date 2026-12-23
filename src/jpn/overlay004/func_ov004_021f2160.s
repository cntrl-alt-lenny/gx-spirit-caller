; func_ov004_021f2160 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021f1920
        .extern func_ov004_021f1e88
        .global func_ov004_021f2160
        .arm
func_ov004_021f2160:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f1e88
    bl func_ov004_021f1920
    add sp, sp, #0x4
    ldmia sp!, {pc}
