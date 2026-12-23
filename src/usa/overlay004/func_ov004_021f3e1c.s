; func_ov004_021f3e1c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021f3c84
        .extern func_ov004_021f3cbc
        .extern func_ov004_021f3cc0
        .extern func_ov004_021f3cf0
        .global func_ov004_021f3e1c
        .arm
func_ov004_021f3e1c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f3cc0
    bl func_ov004_021f3cbc
    bl func_ov004_021f3c84
    bl func_ov004_021f3cf0
    add sp, sp, #0x4
    ldmia sp!, {pc}
