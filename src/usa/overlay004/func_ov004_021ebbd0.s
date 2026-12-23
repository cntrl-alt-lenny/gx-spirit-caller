; func_ov004_021ebbd0 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021ebb4c
        .extern func_ov004_021ebb84
        .extern func_ov004_021ebb88
        .global func_ov004_021ebbd0
        .arm
func_ov004_021ebbd0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ebb88
    bl func_ov004_021ebb84
    bl func_ov004_021ebb4c
    add sp, sp, #0x4
    ldmia sp!, {pc}
