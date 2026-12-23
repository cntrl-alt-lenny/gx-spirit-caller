; func_ov004_021f4d74 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021f4b1c
        .extern func_ov004_021f4c58
        .extern func_ov004_021f4c5c
        .global func_ov004_021f4d74
        .arm
func_ov004_021f4d74:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f4c5c
    bl func_ov004_021f4c58
    bl func_ov004_021f4b1c
    add sp, sp, #0x4
    ldmia sp!, {pc}
