; func_ov004_021ef470 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021ef08c
        .extern func_ov004_021ef12c
        .global func_ov004_021ef470
        .arm
func_ov004_021ef470:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ef12c
    bl func_ov004_021ef08c
    add sp, sp, #0x4
    ldmia sp!, {pc}
