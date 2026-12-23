; func_ov004_021ebde4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021ebd60
        .extern func_ov004_021ebd98
        .extern func_ov004_021ebd9c
        .global func_ov004_021ebde4
        .arm
func_ov004_021ebde4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ebd9c
    bl func_ov004_021ebd98
    bl func_ov004_021ebd60
    add sp, sp, #0x4
    ldmia sp!, {pc}
