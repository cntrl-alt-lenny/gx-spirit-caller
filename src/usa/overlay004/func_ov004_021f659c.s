; func_ov004_021f659c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021f64f8
        .extern func_ov004_021f6554
        .extern func_ov004_021f6558
        .global func_ov004_021f659c
        .arm
func_ov004_021f659c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f6558
    bl func_ov004_021f6554
    bl func_ov004_021f64f8
    add sp, sp, #0x4
    ldmia sp!, {pc}
