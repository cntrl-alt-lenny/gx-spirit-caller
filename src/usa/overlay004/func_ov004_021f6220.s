; func_ov004_021f6220 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021f6118
        .extern func_ov004_021f621c
        .global func_ov004_021f6220
        .arm
func_ov004_021f6220:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f6118
    bl func_ov004_021f621c
    add sp, sp, #0x4
    ldmia sp!, {pc}
