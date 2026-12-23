; func_ov004_021ea62c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021ea5c8
        .extern func_ov004_021ea5fc
        .extern func_ov004_021ea600
        .global func_ov004_021ea62c
        .arm
func_ov004_021ea62c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ea600
    bl func_ov004_021ea5fc
    bl func_ov004_021ea5c8
    add sp, sp, #0x4
    ldmia sp!, {pc}
