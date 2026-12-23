; func_ov004_021f6c50 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021f6ba8
        .extern func_ov004_021f6c04
        .extern func_ov004_021f6c08
        .global func_ov004_021f6c50
        .arm
func_ov004_021f6c50:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f6c08
    bl func_ov004_021f6c04
    bl func_ov004_021f6ba8
    add sp, sp, #0x4
    ldmia sp!, {pc}
