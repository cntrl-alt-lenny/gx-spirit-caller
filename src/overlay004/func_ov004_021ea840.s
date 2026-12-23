; func_ov004_021ea840 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021ea7dc
        .extern func_ov004_021ea810
        .extern func_ov004_021ea814
        .global func_ov004_021ea840
        .arm
func_ov004_021ea840:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ea814
    bl func_ov004_021ea810
    bl func_ov004_021ea7dc
    add sp, sp, #0x4
    ldmia sp!, {pc}
