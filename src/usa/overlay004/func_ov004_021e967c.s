; func_ov004_021e967c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e9618
        .extern func_ov004_021e964c
        .extern func_ov004_021e9650
        .global func_ov004_021e967c
        .arm
func_ov004_021e967c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e9650
    bl func_ov004_021e964c
    bl func_ov004_021e9618
    add sp, sp, #0x4
    ldmia sp!, {pc}
