; func_ov004_021efc20 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021efbbc
        .extern func_ov004_021efbf0
        .extern func_ov004_021efbf4
        .global func_ov004_021efc20
        .arm
func_ov004_021efc20:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021efbf4
    bl func_ov004_021efbf0
    bl func_ov004_021efbbc
    add sp, sp, #0x4
    ldmia sp!, {pc}
