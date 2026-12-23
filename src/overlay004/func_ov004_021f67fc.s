; func_ov004_021f67fc - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021f6758
        .extern func_ov004_021f67b4
        .extern func_ov004_021f67b8
        .global func_ov004_021f67fc
        .arm
func_ov004_021f67fc:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f67b8
    bl func_ov004_021f67b4
    bl func_ov004_021f6758
    add sp, sp, #0x4
    ldmia sp!, {pc}
