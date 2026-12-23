; func_ov004_02200044 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021ffd94
        .extern func_ov004_021fff3c
        .global func_ov004_02200044
        .arm
func_ov004_02200044:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fff3c
    bl func_ov004_021ffd94
    add sp, sp, #0x4
    ldmia sp!, {pc}
