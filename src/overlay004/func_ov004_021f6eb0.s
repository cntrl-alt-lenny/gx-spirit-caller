; func_ov004_021f6eb0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021f6e08
        .extern func_ov004_021f6e64
        .extern func_ov004_021f6e68
        .global func_ov004_021f6eb0
        .arm
func_ov004_021f6eb0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f6e68
    bl func_ov004_021f6e64
    bl func_ov004_021f6e08
    add sp, sp, #0x4
    ldmia sp!, {pc}
