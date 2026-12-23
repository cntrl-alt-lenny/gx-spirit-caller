; func_ov004_021e9e9c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e9cdc
        .extern func_ov004_021e9d88
        .extern func_ov004_021e9d8c
        .global func_ov004_021e9e9c
        .arm
func_ov004_021e9e9c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e9d8c
    bl func_ov004_021e9d88
    bl func_ov004_021e9cdc
    add sp, sp, #0x4
    ldmia sp!, {pc}
