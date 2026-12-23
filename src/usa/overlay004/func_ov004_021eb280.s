; func_ov004_021eb280 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021eb1d4
        .extern func_ov004_021eb238
        .extern func_ov004_021eb23c
        .global func_ov004_021eb280
        .arm
func_ov004_021eb280:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021eb23c
    bl func_ov004_021eb238
    bl func_ov004_021eb1d4
    add sp, sp, #0x4
    ldmia sp!, {pc}
