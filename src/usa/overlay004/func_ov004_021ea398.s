; func_ov004_021ea398 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021ea390
        .extern func_ov004_021ea394
        .global func_ov004_021ea398
        .arm
func_ov004_021ea398:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ea394
    bl func_ov004_021ea390
    add sp, sp, #0x4
    ldmia sp!, {pc}
