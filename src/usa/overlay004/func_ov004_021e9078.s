; func_ov004_021e9078 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e8fb8
        .extern func_ov004_021e9030
        .extern func_ov004_021e9034
        .global func_ov004_021e9078
        .arm
func_ov004_021e9078:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e9034
    bl func_ov004_021e9030
    bl func_ov004_021e8fb8
    add sp, sp, #0x4
    ldmia sp!, {pc}
