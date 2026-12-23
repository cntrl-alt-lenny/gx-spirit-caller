; func_ov004_021eac58 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021eabb4
        .extern func_ov004_021eac10
        .extern func_ov004_021eac14
        .global func_ov004_021eac58
        .arm
func_ov004_021eac58:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021eac14
    bl func_ov004_021eac10
    bl func_ov004_021eabb4
    add sp, sp, #0x4
    ldmia sp!, {pc}
