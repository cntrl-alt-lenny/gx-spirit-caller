; func_ov004_021f3400 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021f32f8
        .extern func_ov004_021f33fc
        .global func_ov004_021f3400
        .arm
func_ov004_021f3400:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f32f8
    bl func_ov004_021f33fc
    add sp, sp, #0x4
    ldmia sp!, {pc}
