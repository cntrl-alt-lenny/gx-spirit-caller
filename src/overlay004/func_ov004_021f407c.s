; func_ov004_021f407c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021f3ee4
        .extern func_ov004_021f3f1c
        .extern func_ov004_021f3f20
        .extern func_ov004_021f3f50
        .global func_ov004_021f407c
        .arm
func_ov004_021f407c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f3f20
    bl func_ov004_021f3f1c
    bl func_ov004_021f3ee4
    bl func_ov004_021f3f50
    add sp, sp, #0x4
    ldmia sp!, {pc}
